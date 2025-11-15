@echo off
REM GitHub Repository Setup Script for Windows
REM สคริปต์สำหรับเตรียมและอัพโหลดโปรเจคขึ้น GitHub (Windows)

setlocal enabledelayedexpansion

echo ========================================
echo  GitHub Repository Setup Script
echo  LM8-IRRD Modbus Library
echo ========================================
echo.

REM ตรวจสอบว่ามี git หรือไม่
git --version >nul 2>&1
if errorlevel 1 (
    echo [ERROR] Git ไม่ได้ติดตั้งบนระบบ
    echo.
    echo กรุณาติดตั้ง Git จาก: https://git-scm.com/download/win
    echo.
    pause
    exit /b 1
)
echo [OK] Git ติดตั้งแล้ว
echo.

REM ตรวจสอบการตั้งค่า git
for /f "tokens=*" %%i in ('git config --global user.name 2^>nul') do set GIT_NAME=%%i
for /f "tokens=*" %%i in ('git config --global user.email 2^>nul') do set GIT_EMAIL=%%i

if "!GIT_NAME!"=="" (
    set /p GIT_NAME="ชื่อของคุณ: "
    git config --global user.name "!GIT_NAME!"
)

if "!GIT_EMAIL!"=="" (
    set /p GIT_EMAIL="Email ของคุณ: "
    git config --global user.email "!GIT_EMAIL!"
)

echo [OK] Git config: !GIT_NAME! ^<!GIT_EMAIL!^>
echo.

REM เตรียมไฟล์
echo ========================================
echo  เตรียมไฟล์สำหรับ GitHub
echo ========================================
echo.

if exist README_GITHUB.md (
    copy /Y README_GITHUB.md README.md >nul
    echo [OK] อัพเดท README.md สำหรับ GitHub
)

REM ลบไฟล์ที่ไม่จำเป็น
del /Q *.o *.a *.exe 2>nul
echo [OK] ลบไฟล์ build แล้ว
echo.

REM เริ่มต้น git repository
echo ========================================
echo  เริ่มต้น Git Repository
echo ========================================
echo.

if exist .git (
    echo [WARNING] Git repository มีอยู่แล้ว
    set /p REINIT="ต้องการเริ่มใหม่หรือไม่? (y/N): "
    if /i "!REINIT!"=="y" (
        rd /s /q .git
        git init
        echo [OK] เริ่มต้น Git repository ใหม่
    )
) else (
    git init
    echo [OK] เริ่มต้น Git repository
)
echo.

REM เพิ่มไฟล์และ commit
echo ========================================
echo  Commit ไฟล์
echo ========================================
echo.

git add .
echo [OK] เพิ่มไฟล์ทั้งหมดแล้ว
echo.

echo ไฟล์ที่จะ commit:
git status --short
echo.

git commit -m "Initial commit: LM8-IRRD Modbus RTU library" -m "Features:" -m "- Full Modbus RTU protocol implementation" -m "- Read weight and control alarms" -m "- RS232/RS485 support" -m "- Comprehensive documentation" -m "- Example applications included"
echo [OK] Commit เรียบร้อย
echo.

REM เชื่อมต่อกับ GitHub
echo ========================================
echo  เชื่อมต่อกับ GitHub
echo ========================================
echo.

set /p GITHUB_USER="GitHub username ของคุณ: "
set /p REPO_NAME="ชื่อ repository (เช่น lm8-modbus): "

set REMOTE_URL=https://github.com/%GITHUB_USER%/%REPO_NAME%.git

git remote remove origin 2>nul
git remote add origin %REMOTE_URL%
echo [OK] เพิ่ม remote: %REMOTE_URL%
echo.

REM บันทึกข้อมูล
echo %GITHUB_USER%> .github_user
echo %REPO_NAME%> .github_repo

REM Push ขึ้น GitHub
echo ========================================
echo  Push ขึ้น GitHub
echo ========================================
echo.

echo [WARNING] กรุณาเตรียม Personal Access Token (PAT) ไว้
echo.
echo วิธีสร้าง PAT:
echo   1. ไปที่ https://github.com/settings/tokens
echo   2. Generate new token (classic)
echo   3. เลือก scope: repo
echo   4. คัดลอก token
echo.
set /p PUSH_READY="พร้อม push แล้วหรือไม่? (y/N): "

if /i "!PUSH_READY!"=="y" (
    git branch -M main
    
    echo.
    echo [INFO] กรุณาใส่ข้อมูล GitHub:
    echo [WARNING] Password ให้ใส่ Personal Access Token แทน
    echo.
    
    git push -u origin main
    
    if errorlevel 1 (
        echo.
        echo [ERROR] Push ไม่สำเร็จ
        echo.
        echo กรุณาตรวจสอบ:
        echo   1. Repository ถูกสร้างบน GitHub แล้ว
        echo   2. Username และ Token ถูกต้อง
        echo   3. Repository name ตรงกัน
        echo.
        pause
        exit /b 1
    )
    
    echo.
    echo [SUCCESS] Push ขึ้น GitHub สำเร็จ!
    echo.
    echo ========================================
    echo  🎉 เสร็จสิ้น!
    echo ========================================
    echo.
    echo โปรเจคของคุณอยู่ที่:
    echo   https://github.com/%GITHUB_USER%/%REPO_NAME%
    echo.
) else (
    echo.
    echo [INFO] ยกเลิก push
    echo เมื่อพร้อมแล้วให้รัน:
    echo   git push -u origin main
    echo.
)

REM แสดงขั้นตอนต่อไป
echo ========================================
echo  ขั้นตอนต่อไป
echo ========================================
echo.
echo 1. ไปที่ GitHub repository:
echo    https://github.com/%GITHUB_USER%/%REPO_NAME%
echo.
echo 2. เพิ่ม Topics:
echo    modbus, rtu, weighing, industrial, c, embedded, rs232, rs485
echo.
echo 3. เพิ่ม Description:
echo    Modbus RTU library for LM8-IRRD weighing controller
echo.
echo 4. อัพเดทโค้ดในอนาคต:
echo    git add .
echo    git commit -m "Your message"
echo    git push
echo.
echo 5. สร้าง Release:
echo    git tag -a v1.0.0 -m "First release"
echo    git push origin v1.0.0
echo.
echo [SUCCESS] ขอให้ใช้งานสนุก! 🚀
echo.

pause
