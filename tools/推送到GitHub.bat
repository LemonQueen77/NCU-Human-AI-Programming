@echo off
chcp 65001 >nul
setlocal
title 南昌大学 - 课程作品集推送到 GitHub
cd /d "%~dp0"

echo  ============================================================
echo    南昌大学 · 个人课程作品集 · 一键推送到 GitHub
echo    课程：人机协同实验
echo  ============================================================
echo.

rem ---------- 第 1 步：检查 GitHub 命令行工具 ----------
where gh >nul 2>nul
if errorlevel 1 (
    echo  [错误] 没有找到 GitHub 命令行工具 gh。
    echo         请先安装：winget install --id GitHub.cli
    echo         安装完成后重新双击本文件。
    echo.
    pause
    exit /b 1
)
echo  [第 1 步] 已找到 GitHub 命令行工具。

rem ---------- 第 2 步：检查是否已登录 GitHub ----------
echo  [第 2 步] 正在检查 GitHub 登录状态...
gh auth status >nul 2>&1
if errorlevel 1 (
    echo         尚未登录，浏览器即将自动打开。
    echo         把屏幕上的一次性代码复制并粘贴到：
    echo         https://github.com/login/device
    echo.
    echo Y| gh auth login --hostname github.com --git-protocol https --web
    if errorlevel 1 (
        echo  [错误] 登录失败或被取消。
        echo.
        pause
        exit /b 1
    )
    echo         登录成功！
) else (
    echo         已登录，无需重复登录。
)
echo.

rem ---------- 第 3 步：填写提交邮箱（可选） ----------
set GH_EMAIL=
set /p GH_EMAIL=  [第 3 步] 请输入你 GitHub 账号绑定的邮箱（直接回车跳过）: 
echo.

rem ---------- 执行推送 ----------
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0push-portfolio.ps1"

echo.
echo  按任意键关闭本窗口...
pause >nul
