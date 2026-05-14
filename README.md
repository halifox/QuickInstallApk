# QuickInstallApk

**右键安装 APK，告别命令行**

开发机常年连着多台设备，临时任务一来就要快速装包查问题。  
每次 adb devices、复制设备号、adb -s、输路径... 一套流程下来手都麻了。

右键安装，选设备，完事。

## 核心功能

- **右键菜单直接安装** - 不用打开终端
- **自动检测设备** - 连上就能用
- **多设备支持** - 一键选择目标设备
- **后台安装** - 不阻塞其他操作

## 截图

![screenshot.png](screenshot/screenshot.png)

## 安装

```powershell
# 编译
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release

# 生成安装程序（需要先安装 NSIS）
makensis installer.nsi
```

运行生成的 `QuickInstallApk-Setup.exe` 完成安装。

## 使用

1. 右键点击任意 `.apk` 文件
2. 选择 **安装到 Android 设备**
3. 选择目标设备
4. 完成

## 前置要求

- Windows 系统
- ADB 环境

## 卸载

Windows 设置 → 应用 → QuickInstallApk → 卸载

## 许可

本项目遵循 [GPL-3.0 License](LICENSE)。

