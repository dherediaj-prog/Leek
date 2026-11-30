plugins {
    kotlin("jvm") version "2.4.21"
    id("org.jetbrains.intellij.platform") version "2.20.1"
}

group = "local.leek"
version = "1.0.2"

val clionHome = providers.gradleProperty("clionHome")
    .orElse(providers.environmentVariable("CLION_HOME"))
    .orNull
    ?: error("Set -PclionHome to your CLion installation directory or define CLION_HOME.")

repositories {
    mavenCentral()
    intellijPlatform {
        defaultRepositories()
    }
}

kotlin {
    compilerOptions {
        jvmTarget.set(org.jetbrains.kotlin.gradle.dsl.JvmTarget.JVM_17)
    }
}

dependencies {
    intellijPlatform {
        local(clionHome)
    }
}

intellijPlatform {
    pluginConfiguration {
        ideaVersion {
            sinceBuild = "263"
        }
    }
}
