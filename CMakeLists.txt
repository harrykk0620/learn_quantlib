cmake_minimum_required(VERSION 3.10)
project(LearnQuantLib)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)

# --- 方式 B (修正版): 手动查找 QuantLib (使用新的构建目录) ---
# 告诉 CMake 在哪里查找 QuantLib 的配置文件
# 注意：路径要指向包含 QuantLibConfig.cmake 的目录
# 通常是 <build_dir>/lib/cmake/QuantLib 或 <build_dir>/cmake 或 <build_dir> (根据实际生成位置)
# 首先检查 D:\QuantLib\build_dynamic_dll\lib\cmake\QuantLib
# 如果没有，检查 D:\QuantLib\build_dynamic_dll\cmake
# 如果还没有，检查 D:\QuantLib\build_dynamic_dll
# set(QuantLib_DIR "D:/QuantLib/build_dynamic_dll/lib/cmake/QuantLib") # 可能的路径1
set(QuantLib_DIR "D:/QuantLib/build_dynamic_dll/cmake")           # 可能的路径2
# set(QuantLib_DIR "D:/QuantLib/build_dynamic_dll")                 # 可能的路径3 (最后尝试)

# 查找 QuantLib 包 (只获取库文件信息)
find_package(QuantLib REQUIRED NO_DEFAULT_PATH)

# 添加你的可执行文件
# 使用 GLOB 收集 src 目录下的所有 .cpp 文件
file(GLOB_RECURSE SOURCES "src/*.cpp") # GLOB_RECURSE 会递归搜索子目录

# 添加可执行文件，并关联收集到的源文件
add_executable(LearnQuantLib ${SOURCES})

# 手动设置包含目录 (强制使用你自己的构建目录)
target_include_directories(LearnQuantLib PRIVATE
    "D:/QuantLib/build_dynamic_dll/include" # 强制使用你的头文件
    # 如果需要 Boost 头文件，也在这里手动指定
    # "D:/boost_1_90_0" # 示例路径
)

# 链接到 QuantLib 库
target_link_libraries(LearnQuantLib PRIVATE QuantLib::QuantLib)

# --- 方式 B 结束 ---