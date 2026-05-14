# QuickInstallApk

**右键安装 APK，告别命令行**

开发机常年连着多台设备，临时任务一来就要快速装包查问题。  
每次 adb devices、复制设备号、adb -s、输路径... 一套流程下来手都麻了。

右键安装，选设备，完事。

## 截图

![screenshot.png](screenshot/screenshot.png)

## 构建

```powershell
# 编译
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release

# 生成安装程序（需要先安装 NSIS）
makensis installer.nsi
```

## 安装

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

## 技术重点

### 1. Windows Shell 扩展开发
- COM 接口实现（IUnknown, IShellExtInit, IContextMenu3）
- 右键菜单集成
- DLL 注册和注销

### 2. 异步设备查询机制
- IContextMenu3 接口实现
- 后台线程查询 ADB 设备
- WM_INITMENUPOPUP 延迟加载菜单
- CRITICAL_SECTION 线程同步

### 3. ADB 集成
- 执行 adb devices 获取设备列表
- 解析设备信息（serial, model, name）
- 执行 adb install 安装 APK

### 4. 进程管理
- CreateProcess 执行命令
- 管道重定向捕获输出
- 进程超时控制

### 5. NSIS 安装程序
- 版本检测和冲突处理
- Shell 扩展注册（regsvr32）
- 卸载后提示重启资源管理器

## 技术难点

### 1. 避免 UI 阻塞
- **问题**：QueryContextMenu 在 UI 线程，adb devices 可能很慢
- **解决**：后台线程查询 + 延迟填充菜单

### 2. 线程安全
- **问题**：多线程访问设备列表
- **解决**：CRITICAL_SECTION 保护共享数据

### 3. Shell 扩展生命周期
- **问题**：DLL 被 explorer.exe 加载，卸载需要重启
- **解决**：卸载时提示用户重启资源管理器

### 4. 版本升级
- **问题**：旧版本 DLL 被占用无法覆盖
- **解决**：安装前检测版本，要求手动卸载

### 5. UTF-8 编码处理
- **问题**：ADB 输出可能包含中文设备名
- **解决**：MultiByteToWideChar 转换 + MSVC /utf-8 编译选项

## 许可

本项目遵循 [GPL-3.0 License](LICENSE)。

