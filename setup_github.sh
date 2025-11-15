#!/bin/bash
#
# GitHub Repository Setup Script
# สคริปต์สำหรับเตรียมและอัพโหลดโปรเจคขึ้น GitHub
#

set -e  # Exit on error

# สี ANSI สำหรับ output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# ฟังก์ชันแสดงข้อความ
print_info() {
    echo -e "${BLUE}ℹ ${NC}$1"
}

print_success() {
    echo -e "${GREEN}✓${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}⚠${NC} $1"
}

print_error() {
    echo -e "${RED}✗${NC} $1"
}

print_header() {
    echo -e "\n${BLUE}═══════════════════════════════════════════${NC}"
    echo -e "${BLUE} $1${NC}"
    echo -e "${BLUE}═══════════════════════════════════════════${NC}\n"
}

# ตรวจสอบว่ามี git หรือไม่
check_git() {
    if ! command -v git &> /dev/null; then
        print_error "Git ไม่ได้ติดตั้งบนระบบ"
        print_info "กรุณาติดตั้ง Git ด้วยคำสั่ง:"
        echo "  Ubuntu/Debian: sudo apt install git"
        echo "  macOS: brew install git"
        exit 1
    fi
    print_success "Git ติดตั้งแล้ว ($(git --version))"
}

# ตรวจสอบการตั้งค่า git
check_git_config() {
    local git_name=$(git config --global user.name 2>/dev/null || echo "")
    local git_email=$(git config --global user.email 2>/dev/null || echo "")
    
    if [ -z "$git_name" ] || [ -z "$git_email" ]; then
        print_warning "Git ยังไม่ได้ตั้งค่า user.name และ user.email"
        echo -n "ชื่อของคุณ: "
        read git_name
        echo -n "Email ของคุณ: "
        read git_email
        
        git config --global user.name "$git_name"
        git config --global user.email "$git_email"
        print_success "ตั้งค่า Git config เรียบร้อย"
    else
        print_success "Git config: $git_name <$git_email>"
    fi
}

# เตรียมไฟล์สำหรับ GitHub
prepare_files() {
    print_header "เตรียมไฟล์สำหรับ GitHub"
    
    # แทนที่ README.md ด้วยเวอร์ชัน GitHub
    if [ -f "README_GITHUB.md" ]; then
        cp README_GITHUB.md README.md
        print_success "อัพเดท README.md สำหรับ GitHub"
    fi
    
    # ลบไฟล์ที่ไม่จำเป็น
    rm -f *.o *.a example_usage lm8_controller 2>/dev/null || true
    print_success "ลบไฟล์ build แล้ว"
    
    # เช็คไฟล์ที่จะ commit
    print_info "ไฟล์ที่จะอัพโหลด:"
    ls -1 *.c *.h *.md Makefile LICENSE 2>/dev/null || true
}

# เริ่มต้น git repository
init_git_repo() {
    print_header "เริ่มต้น Git Repository"
    
    if [ -d ".git" ]; then
        print_warning "Git repository มีอยู่แล้ว"
        echo -n "ต้องการเริ่มใหม่หรือไม่? (y/N): "
        read answer
        if [ "$answer" = "y" ] || [ "$answer" = "Y" ]; then
            rm -rf .git
            git init
            print_success "เริ่มต้น Git repository ใหม่"
        fi
    else
        git init
        print_success "เริ่มต้น Git repository"
    fi
}

# เพิ่มไฟล์และ commit
commit_files() {
    print_header "Commit ไฟล์"
    
    # เพิ่มไฟล์ทั้งหมด
    git add .
    print_success "เพิ่มไฟล์ทั้งหมดแล้ว"
    
    # แสดงไฟล์ที่จะ commit
    print_info "ไฟล์ที่จะ commit:"
    git status --short
    
    # Commit
    git commit -m "Initial commit: LM8-IRRD Modbus RTU library

Features:
- Full Modbus RTU protocol implementation
- Read weight and control alarms
- RS232/RS485 support
- Comprehensive documentation
- Example applications included"
    
    print_success "Commit เรียบร้อย"
}

# เพิ่ม remote repository
add_remote() {
    print_header "เชื่อมต่อกับ GitHub"
    
    echo -n "GitHub username ของคุณ: "
    read github_user
    
    echo -n "ชื่อ repository (เช่น lm8-modbus): "
    read repo_name
    
    local remote_url="https://github.com/$github_user/$repo_name.git"
    
    # ลบ remote เก่า (ถ้ามี)
    git remote remove origin 2>/dev/null || true
    
    # เพิ่ม remote ใหม่
    git remote add origin "$remote_url"
    print_success "เพิ่ม remote: $remote_url"
    
    # เก็บข้อมูลไว้
    echo "$github_user" > .github_user
    echo "$repo_name" > .github_repo
}

# Push ขึ้น GitHub
push_to_github() {
    print_header "Push ขึ้น GitHub"
    
    print_warning "กรุณาเตรียม Personal Access Token (PAT) ไว้"
    print_info "วิธีสร้าง PAT:"
    echo "  1. ไปที่ https://github.com/settings/tokens"
    echo "  2. Generate new token (classic)"
    echo "  3. เลือก scope: repo"
    echo "  4. คัดลอก token"
    echo ""
    echo -n "พร้อม push แล้วหรือไม่? (y/N): "
    read answer
    
    if [ "$answer" = "y" ] || [ "$answer" = "Y" ]; then
        # ตั้งชื่อ branch เป็น main
        git branch -M main
        
        # Push
        print_info "กรุณาใส่ข้อมูล GitHub:"
        print_warning "Password ให้ใส่ Personal Access Token แทน"
        
        if git push -u origin main; then
            print_success "Push ขึ้น GitHub สำเร็จ!"
            
            # อ่านข้อมูล repository
            local github_user=$(cat .github_user 2>/dev/null || echo "yourusername")
            local repo_name=$(cat .github_repo 2>/dev/null || echo "lm8-modbus")
            
            echo ""
            print_success "🎉 เสร็จสิ้น! โปรเจคของคุณอยู่ที่:"
            echo "  https://github.com/$github_user/$repo_name"
        else
            print_error "Push ไม่สำเร็จ"
            print_info "กรุณาตรวจสอบ:"
            echo "  1. Repository ถูกสร้างบน GitHub แล้ว"
            echo "  2. Username และ Token ถูกต้อง"
            echo "  3. Repository name ตรงกัน"
            exit 1
        fi
    else
        print_info "ยกเลิก push"
        print_info "เมื่อพร้อมแล้วให้รัน:"
        echo "  git push -u origin main"
    fi
}

# แสดงขั้นตอนต่อไป
show_next_steps() {
    print_header "ขั้นตอนต่อไป"
    
    local github_user=$(cat .github_user 2>/dev/null || echo "yourusername")
    local repo_name=$(cat .github_repo 2>/dev/null || echo "lm8-modbus")
    
    echo "1. ไปที่ GitHub repository:"
    echo "   https://github.com/$github_user/$repo_name"
    echo ""
    echo "2. เพิ่ม Topics:"
    echo "   modbus, rtu, weighing, industrial, c, embedded, rs232, rs485"
    echo ""
    echo "3. เพิ่ม Description:"
    echo "   Modbus RTU library for LM8-IRRD weighing controller"
    echo ""
    echo "4. อัพเดทโค้ดในอนาคต:"
    echo "   git add ."
    echo "   git commit -m \"Your message\""
    echo "   git push"
    echo ""
    echo "5. สร้าง Release:"
    echo "   git tag -a v1.0.0 -m \"First release\""
    echo "   git push origin v1.0.0"
    echo ""
    
    print_success "ขอให้ใช้งานสนุก! 🚀"
}

# ฟังก์ชันหลัก
main() {
    clear
    print_header "🚀 GitHub Repository Setup Script"
    print_info "สคริปต์สำหรับอัพโหลด LM8-IRRD Modbus Library ขึ้น GitHub"
    echo ""
    
    # ตรวจสอบ git
    check_git
    check_git_config
    
    # เตรียมไฟล์
    prepare_files
    
    # เริ่มต้น git
    init_git_repo
    
    # Commit
    commit_files
    
    # เพิ่ม remote
    add_remote
    
    # Push
    push_to_github
    
    # แสดงขั้นตอนต่อไป
    show_next_steps
}

# รันฟังก์ชันหลัก
main
