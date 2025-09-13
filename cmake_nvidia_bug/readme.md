# cmake 3.16版本英伟达编译问题定位
## 问题描述
在cmake 3.16版本`include_directorys`添加 cudatoolkit 头文件路径失效
```
include_directorys(/usr/local/cuda-12.6/include)
```
cmake 3.15与3.16生成的cmake flag.txt如下
```

```
## 失效原因
通过定位源码中`include_directorys`函数的实现，锁定到如下代码
```c++
// 代码位置：cmake-3.16.9/Source/cmLocalGenerator.cxx:1093-1105
// Checks if this is not an excluded (implicit) include directory.
auto notExcluded = [this, &implicitSet, &implicitExclude,
                    &lang](std::string const& dir) {
return (
    // Do not exclude directories that are not in an excluded set.
    ((!cmContains(implicitSet, cmSystemTools::GetRealPath(dir))) &&
    (!cmContains(implicitExclude, dir)))
    // Do not exclude entries of the CPATH environment variable even though
    // they are implicitly searched by the compiler.  They are meant to be
    // user-specified directories that can be re-ordered or converted to
    // -isystem without breaking real compiler builtin headers.
    || ((lang == "C" || lang == "CXX") && cmContains(this->EnvCPATH, dir)));
};
```
这段逻辑主要是判断入参`dir`是否在`implicitSet`中存在，存在则返回false，否则返回true。
通过编译debug版本的cmake 3.16.9，gdb调试可以打印`implicitSet`的值如下：
```sh
[
    "/usr/local/cuda-12.6/target/x86-64/include",
    ...
]
```
可以看到`/usr/cuda-12.6/include`并不在其中，但实际返回了false。原因是`cmSystemTools::GetRealPath`函数，该函数是对c标准函数`realpath`的封装，会解析软链接到实际位置。而`/usr/cuda-12.6/include`实际是一个软链接。
```c++
// 代码位置: cmake-3.16.9/Source/kwsys/SystemTools.cxx:2962-2968
std::string SystemTools::GetRealPath(const std::string& path,
                                     std::string* errorMessage)
{
  std::string ret;
  Realpath(path, ret, errorMessage);
  return ret;
}
// 代码位置: cmake-3.16.9/Source/kwsys/SystemTools.cxx:315-336
inline void Realpath(const std::string& path, std::string& resolved_path,
                     std::string* errorMessage = nullptr)
{
  char resolved_name[KWSYS_SYSTEMTOOLS_MAXPATH];

  errno = 0;
  char* ret = realpath(path.c_str(), resolved_name);
  if (ret) {
    resolved_path = ret;
  } else if (errorMessage) {
    if (errno) {
      *errorMessage = strerror(errno);
    } else {
      *errorMessage = "Unknown error.";
    }

    resolved_path = "";
  } else {
    // if path resolution fails, return what was passed in
    resolved_path = path;
  }
}
```
到此解答了cmake 3.16版本`include_directorys(/usr/local/cuda-12.6/include)`命令失效的原因。但为什么cmake 3.15版本与3.17版本能够正常添加？
## 更进一步
对比cmake 3.15版本的代码，能够发现3.15版本没有解析软链接，因此可以正常添加。
```c++
// 代码位置: cmake-3.15.7/Source/cmLocalGenerator.cxx:1026-1039
// Checks if this is not an excluded (implicit) include directory.
auto notExcluded = [this, &implicitSet, &implicitExclude,
                    &lang](std::string const& dir) {
return (
    // Do not exclude directories that are not in an excluded set.
    ((implicitSet.find(dir) == implicitSet.end()) &&
    (implicitExclude.find(dir) == implicitExclude.end()))
    // Do not exclude entries of the CPATH environment variable even though
    // they are implicitly searched by the compiler.  They are meant to be
    // user-specified directories that can be re-ordered or converted to
    // -isystem without breaking real compiler builtin headers.
    || ((lang == "C" || lang == "CXX") &&
        (this->EnvCPATH.find(dir) != this->EnvCPATH.end())));
};
```
对比cmake 3.17版本的代码，发现3.17在解析软链接情况下，仍能正常添加。
```c++
// 代码位置:cmake-3.17.0/Source/cmLocalGenerator.cxx:1180-1192
// Checks if this is not an excluded (implicit) include directory.
auto notExcluded = [this, &implicitSet, &implicitExclude,
                    &lang](std::string const& dir) {
return (
    // Do not exclude directories that are not in an excluded set.
    ((!cmContains(implicitSet, this->GlobalGenerator->GetRealPath(dir))) &&
    (!cmContains(implicitExclude, dir)))
    // Do not exclude entries of the CPATH environment variable even though
    // they are implicitly searched by the compiler.  They are meant to be
    // user-specified directories that can be re-ordered or converted to
    // -isystem without breaking real compiler builtin headers.
    || ((lang == "C" || lang == "CXX") && cmContains(this->EnvCPATH, dir)));
};
```
通过gdb打印`implicitSet`可以看到，cudatoolkit的头文件目录被移除了。
```sh
[
    ""
]
```
在代码中定位发现`implicitSet`读取`CMAKE_CUDA_IMPLICIT_INCLUDE_DIRECTORIES`变量，该变量在``
```cmake
# 代码位置: cmake_nvidia_bug/cmake/cmake-3.17.0/Modules/CMakeTestCUDACompiler.cmake:81-91
# Remove the CUDA Toolkit include directories from the set of
# implicit system include directories.
# This resolves the issue that NVCC doesn't specify these
# includes as SYSTEM includes when compiling device code, and sometimes
# they contain headers that generate warnings, so let users mark them
# as SYSTEM explicitly
if(CMAKE_CUDA_TOOLKIT_INCLUDE_DIRECTORIES)
list(REMOVE_ITEM CMAKE_CUDA_IMPLICIT_INCLUDE_DIRECTORIES
    ${CMAKE_CUDA_TOOLKIT_INCLUDE_DIRECTORIES}
    )
endif()
```
对比这段代码在cmake 3.17中添加，之前版本均没有，从3.17开始cudatoolkit头文件目录不再视为系统路径。

## 最后
写的比较抽象，细节后续逐渐补充。