#!/bin/bash
# build_plugin.sh
# ROS Protobuf Bridge 插件构建和安装脚本

set -e  # 遇到错误立即退出

# 颜色定义
RED='\\033[0;31m'
GREEN='\\033[0;32m'
YELLOW='\\033[1;33m'
BLUE='\\033[0;34m'
NC='\\033[0m' # No Color

# 打印带颜色的消息
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 获取脚本所在目录
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

# 默认参数
BUILD_TYPE="Release"
INSTALL_PREFIX="/usr/local"
BUILD_AS_PLUGIN="ON"
INSTALL_CMAKE_FILES="ON"
CLEAN_BUILD="false"
RUN_TESTS="false"

# 解析命令行参数
while [[ $# -gt 0 ]]; do
    case $1 in
        -t|--build-type)
            BUILD_TYPE="$2"
            shift 2
            ;;
        -p|--prefix)
            INSTALL_PREFIX="$2"
            shift 2
            ;;
        --no-plugin)
            BUILD_AS_PLUGIN="OFF"
            shift
            ;;
        --no-cmake-files)
            INSTALL_CMAKE_FILES="OFF"
            shift
            ;;
        -c|--clean)
            CLEAN_BUILD="true"
            shift
            ;;
        --test)
            RUN_TESTS="true"
            shift
            ;;
        -h|--help)
            echo "用法: $0 [选项]"
            echo "选项:"
            echo "  -t, --build-type TYPE    构建类型 (Debug|Release|RelWithDebInfo) [默认: Release]"
            echo "  -p, --prefix PATH        安装前缀 [默认: /usr/local]"
            echo "  --no-plugin              不构建为插件模式"
            echo "  --no-cmake-files         不安装CMake配置文件"
            echo "  -c, --clean              清理构建目录"
            echo "  --test                   运行测试"
            echo "  -h, --help               显示此帮助信息"
            exit 0
            ;;
        *)
            print_error "未知选项: $1"
            exit 1
            ;;
    esac
done

print_info "ROS Protobuf Bridge 插件构建脚本"
print_info "================================"
print_info "项目目录: $PROJECT_DIR"
print_info "构建类型: $BUILD_TYPE"
print_info "安装前缀: $INSTALL_PREFIX"
print_info "插件模式: $BUILD_AS_PLUGIN"
print_info "CMAKE文件: $INSTALL_CMAKE_FILES"
echo

# 检查依赖
print_info "检查依赖..."

# 检查CMake
if ! command -v cmake &> /dev/null; then
    print_error "CMake 未安装"
    exit 1
fi

# 检查Protobuf
if ! command -v protoc &> /dev/null; then
    print_error "Protocol Buffers 编译器未安装"
    print_info "请运行: sudo apt install protobuf-compiler libprotobuf-dev"
    exit 1
fi

# 检查ROS环境
if [ -z "$ROS_DISTRO" ]; then
    print_warning "未检测到ROS环境，请确保已source ROS setup文件"
else
    print_success "检测到ROS $ROS_DISTRO 环境"
fi

# 进入项目目录
cd "$PROJECT_DIR"

# 创建或清理构建目录
BUILD_DIR="$PROJECT_DIR/build"
if [ "$CLEAN_BUILD" = "true" ] || [ ! -d "$BUILD_DIR" ]; then
    print_info "准备构建目录..."
    rm -rf "$BUILD_DIR"
    mkdir -p "$BUILD_DIR"
fi

cd "$BUILD_DIR"

# 配置项目
print_info "配置CMake..."
cmake .. \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_INSTALL_PREFIX="$INSTALL_PREFIX" \
    -DBUILD_AS_PLUGIN="$BUILD_AS_PLUGIN" \
    -DINSTALL_CMAKE_FILES="$INSTALL_CMAKE_FILES"

if [ $? -ne 0 ]; then
    print_error "CMake配置失败"
    exit 1
fi

# 构建项目
print_info "构建项目..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    print_error "构建失败"
    exit 1
fi

print_success "构建完成"

# 运行测试（如果请求）
if [ "$RUN_TESTS" = "true" ]; then
    print_info "运行测试..."
    if [ -f "test_protobuf_generation" ]; then
        ./test_protobuf_generation
        if [ $? -eq 0 ]; then
            print_success "测试通过"
        else
            print_error "测试失败"
            exit 1
        fi
    else
        print_warning "测试可执行文件不存在"
    fi
fi

# 安装（如果是插件模式）
if [ "$BUILD_AS_PLUGIN" = "ON" ]; then
    print_info "安装插件..."
    if [ "$INSTALL_PREFIX" = "/usr/local" ] || [[ "$INSTALL_PREFIX" == /usr/* ]]; then
        # 需要sudo权限
        sudo make install
    else
        # 用户目录，不需要sudo
        make install
    fi
    
    if [ $? -eq 0 ]; then
        print_success "插件安装完成"
        print_info "安装位置: $INSTALL_PREFIX"
        echo
        print_info "使用方法:"
        echo "  1. 在其他项目的CMakeLists.txt中添加:"
        echo "     find_package(RosProtobufBridge REQUIRED)"
        echo "  2. 或者在catkin项目中添加依赖:"
        echo "     find_package(catkin REQUIRED COMPONENTS ros_protobuf_bridge)"
        echo
    else
        print_error "安装失败"
        exit 1
    fi
fi

print_success "所有操作完成！"

# 如果在catkin工作空间中，提醒重新构建
if [ -n "$CATKIN_WS" ] || [ -f "../package.xml" ]; then
    echo
    print_info "提示: 如果在catkin工作空间中开发，请运行:"
    echo "  cd \$CATKIN_WS && catkin_make"
fi
