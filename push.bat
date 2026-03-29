@echo off
chcp 65001 >nul
set PATH=%PATH%;C:\Program Files\Git\cmd
cd /d "C:\Users\13611\.qclaw\workspace\MICA"

echo Configuring Git...
git config --global user.email "13611200842@163.com"
git config --global user.name "WilliamWangPeng"
git config --global credential.helper store

echo.
echo Pushing to GitHub...
echo Using URL: https://github.com/WilliamWangPeng/MICA-Extended.git
echo.

git remote set-url origin https://github.com/WilliamWangPeng/MICA-Extended.git
git remote -v

echo.
echo Logging in to GitHub...
git config --global credential.useHttpPath true

echo wp19904444 | git push -u origin master --force

if %ERRORLEVEL% EQU 0 (
    echo.
    echo SUCCESS! Repository pushed to GitHub!
    echo URL: https://github.com/WilliamWangPeng/MICA-Extended
) else (
    echo.
    echo Push failed. Please check your credentials and network.
)

pause
