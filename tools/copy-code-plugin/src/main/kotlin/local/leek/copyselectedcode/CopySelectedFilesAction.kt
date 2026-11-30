package local.leek.copyselectedcode

import com.intellij.notification.NotificationGroupManager
import com.intellij.notification.NotificationType
import com.intellij.openapi.actionSystem.AnAction
import com.intellij.openapi.actionSystem.AnActionEvent
import com.intellij.openapi.actionSystem.CommonDataKeys
import com.intellij.openapi.actionSystem.LangDataKeys
import com.intellij.openapi.application.ApplicationManager
import com.intellij.openapi.ide.CopyPasteManager
import com.intellij.openapi.progress.ProgressIndicator
import com.intellij.openapi.progress.Task
import com.intellij.openapi.project.Project
import com.intellij.openapi.vfs.VirtualFile
import com.intellij.psi.PsiDirectory
import com.intellij.psi.PsiElement
import com.intellij.psi.PsiFile
import java.awt.datatransfer.StringSelection
import java.io.IOException

class CopySelectedFilesAction : AnAction() {
    override fun update(event: AnActionEvent) {
        val files = selectedFiles(event)
        event.presentation.isEnabled = files.any { !it.isDirectory }
    }

    override fun actionPerformed(event: AnActionEvent) {
        val project = event.project ?: return
        val files = selectedFiles(event).filter { it.isValid && !it.isDirectory && it.isInLocalFileSystem }
        val basePath = project.basePath

        if (files.isEmpty() || basePath == null) {
            notify(project, "Select one or more files inside the project.", NotificationType.WARNING)
            return
        }

        object : Task.Backgroundable(project, "Copying selected file contents", true) {
            override fun run(indicator: ProgressIndicator) {
                try {
                    val entries = mutableListOf<Pair<String, String>>()
                    val skippedFiles = mutableListOf<String>()

                    for (file in files) {
                        indicator.checkCanceled()
                        val relativePath = relativePath(basePath, file)
                        if (relativePath == null) {
                            skippedFiles += file.name
                            continue
                        }

                        val content = String(file.contentsToByteArray(), file.charset)
                        entries += relativePath to content
                    }

                    if (entries.isEmpty()) {
                        ApplicationManager.getApplication().invokeLater {
                            notify(project, "No selected files are inside the project directory.", NotificationType.WARNING)
                        }
                        return
                    }

                    val clipboardText =
                        entries.joinToString(separator = "\n\n") { (path, content) -> "// $path\n$content" }

                    ApplicationManager.getApplication().invokeLater {
                        CopyPasteManager.getInstance().setContents(StringSelection(clipboardText))
                        val skippedMessage = if (skippedFiles.isEmpty()) {
                            ""
                        } else {
                            " Skipped ${skippedFiles.size} file(s) outside the project directory."
                        }
                        notify(project, "Copied ${entries.size} file(s) to the clipboard.$skippedMessage", NotificationType.INFORMATION)
                    }
                } catch (error: IOException) {
                    ApplicationManager.getApplication().invokeLater {
                        notify(project, "Could not read the selected files: ${error.message}", NotificationType.ERROR)
                    }
                }
            }
        }.queue()
    }

    private fun selectedFiles(event: AnActionEvent): List<VirtualFile> {
        val virtualFiles = event.getData(CommonDataKeys.VIRTUAL_FILE_ARRAY).orEmpty().toList()
        val psiFiles = event.getData(LangDataKeys.PSI_ELEMENT_ARRAY)
            .orEmpty()
            .mapNotNull(::virtualFileOf)
        val singleFile = event.getData(CommonDataKeys.VIRTUAL_FILE)?.let(::listOf).orEmpty()

        return (virtualFiles + psiFiles + singleFile).distinctBy(VirtualFile::getPath)
    }

    private fun virtualFileOf(element: PsiElement): VirtualFile? = when (element) {
        is PsiFile -> element.virtualFile
        is PsiDirectory -> element.virtualFile
        else -> element.containingFile?.virtualFile
    }

    private fun relativePath(basePath: String, file: VirtualFile): String? {
        val root = java.io.File(basePath).canonicalFile.toPath()
        val selected = java.io.File(file.path).canonicalFile.toPath()
        if (!selected.startsWith(root) || selected == root) return null
        return root.relativize(selected).toString().replace('\\', '/')
    }

    private fun notify(project: Project, message: String, type: NotificationType) {
        NotificationGroupManager.getInstance()
            .getNotificationGroup("Copy Selected Code")
            .createNotification(message, type)
            .notify(project)
    }
}
