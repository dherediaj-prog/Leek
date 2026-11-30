# Copy Selected Code

CLion/IntelliJ Platform plugin that adds **Copy Selected Code (with Project Paths)** to the Project tool window's context menu and the **Tools** menu. Select multiple files, right-click, and choose the action to copy their complete contents into one clipboard entry. Each file is preceded by its path relative to the project root, for example:

```text
// src/main.cpp
#include <iostream>
...

// include/device.h
#pragma once
...
```

Only local files under the project root are copied. Files outside that directory are skipped and reported.

## Build and install

Requires JDK 25 and Gradle 9.2 or later. From this directory, point `clionHome` at your CLion installation and run:

```powershell
gradle -PclionHome="C:\Program Files\JetBrains\CLion 2026.2.4.1" buildPlugin
```

The installable ZIP is created in `build\distributions`. In CLion, open **Settings | Plugins**, click the gear icon, choose **Install Plugin from Disk...**, and select that ZIP. Restart the IDE when prompted.
