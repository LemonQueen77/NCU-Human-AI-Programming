@echo off
chcp 65001 >nul
title 第5周单摆实验 - 推送到 GitHub
cd /d "%~dp0.."

echo  ============================================================
echo   第5周单摆实验作品集 - 推送到 GitHub
echo  ============================================================
echo.
echo  目标仓库：https://github.com/LemonQueen77/NCU-Human-AI-Programming
echo.
echo  首次推送会弹出 GitHub 登录窗口，请按提示完成授权
echo  （设备码或浏览器登录），授权一次后以后就不用再登录了。
echo.
echo  ------------------------------------------------------------
git push -u origin main
echo  ------------------------------------------------------------
echo.

if %errorlevel%==0 (
    echo  [成功] 推送完成！打开上面的仓库链接即可在浏览器验收作品集。
) else (
    echo  [未完成] 推送失败。请检查网络后重新双击本文件，并完成 GitHub 登录授权。
)
echo.
pause
