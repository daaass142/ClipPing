# <img width="48" height="48" alt="clipboard" src="https://github.com/user-attachments/assets/45f546a7-ed2b-4d29-838a-7532220ffee9" /> ClipPing（剪贴板视觉提示）

适用于 Windows 的剪贴板视觉提示工具。每当你复制内容使剪贴板更新时，ClipPing 会在当前活动窗口上短暂闪烁一层视觉提示，让你即时确认复制操作已生效。

https://github.com/user-attachments/assets/38db2a32-c694-41a0-b3d8-7532220ffee9

## 特性亮点

- 全中文界面，支持随 Windows 系统自动切换深色/浅色模式（含托盘菜单、设置与关于对话框）
- 原生 C++20 + Win32 + GDI+ 实现，零第三方运行库依赖，体积极小、资源占用极低
- 提供 6 种视觉提示样式与自定义颜色，支持实时预览

## 安装

### Winget（原版）

```
winget install KevinGosse.ClipPing
```

### 安装包

从 [Releases](https://github.com/daaass142/ClipPing/releases) 下载 `ClipPing-Setup.exe` 安装。

### 便携版

直接下载单文件 `ClipPing.exe` 运行，无需安装。

## 使用方法

ClipPing 在后台运行，并在系统托盘显示图标。每次复制内容时，当前活动窗口边缘会短暂闪过一层提示效果。

右键点击托盘图标可打开菜单：
- **设置** - 配置提示外观与开机自启
- **关于** - 查看版本与项目链接
- **退出** - 关闭 ClipPing

双击托盘图标可直接打开设置窗口。

## 提示样式

ClipPing 内置 6 种样式，可在设置窗口中自由选择并自定义颜色：

| 样式 | 说明 |
|------|------|
| 顶部渐变 | 窗口顶部的渐变提示条（默认） |
| 底部渐变 | 窗口底部的渐变提示条 |
| 左侧渐变 | 窗口左侧边缘的渐变提示条 |
| 右侧渐变 | 窗口右侧边缘的渐变提示条 |
| 边框 | 环绕整个窗口的实色边框 |
| 光晕 | 四周边缘的发光渐变效果 |

## 设置项

- **提示颜色** - 使用系统取色器自定义任意颜色
- **提示样式** - 从 6 种样式中任选一种
- **预览效果** - 实时预览当前外观设置
- **开机自动启动** - 登录 Windows 时自动启动 ClipPing

配置文件保存在 `%LOCALAPPDATA%\ClipPing\settings.ini`。

## 系统要求

- Windows 10 1607 或更高版本
- x64 架构

## 从源码构建

使用 Visual Studio 2026 打开 `src/ClipPing.sln`，选择 `Release / x64` 配置构建，输出文件位于 `build/` 目录。

## 许可证

[MIT](LICENSE)
