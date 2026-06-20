#include"pch.h"
#include"函数声明.hpp"
/**
 * @brief 创建一个指定大小的文件（如果存在同名文件则强制覆盖）
 * @param filePath 文件的绝对路径（包含文件名和后缀），类型为 wchar_t*
 * @param fileSize 需要创建的文件大小（单位：字节），类型为 long
 * @return 1 成功；0 失败
 */
int CreatFile(wchar_t* filePath, long fileSize) {
    if (filePath == nullptr || fileSize < 0) {
        return 0; // 防御性检查：路径不能为空，大小不能为负数
    }

    HANDLE hFile = CreateFileW(
        filePath,                   // 文件绝对路径
        GENERIC_WRITE,              // 写入权限
        0,                          // 独占访问，不共享
        NULL,                       // 默认安全属性
        CREATE_ALWAYS,              // 始终创建新文件，若存在同名文件则覆盖
        FILE_ATTRIBUTE_HIDDEN,      // 隐藏文件属性
        NULL                        // 无模板文件
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        return 0;
    }

    int success = 0;

    // 将 long 类型的文件大小赋值给 LARGE_INTEGER 以兼容 SetFilePointerEx
    LARGE_INTEGER liDistanceToMove;
    liDistanceToMove.QuadPart = fileSize;

    // 将文件指针移动到目标大小位置
    if (SetFilePointerEx(hFile, liDistanceToMove, NULL, FILE_BEGIN)) {
        // 截断文件到当前指针位置，完成空间分配和大小设定
        if (SetEndOfFile(hFile)) {
            success = 1;
        }
    }

    CloseHandle(hFile);
    return success;
}
extern "C" __declspec(dllexport) const char* getID()
{
    return"文件占用.dll";
}
extern "C" __declspec(dllexport) const char* getVersion()
{
    return"0.1";
}
extern "C" __declspec(dllexport) const char* help()
{
    return"创建指定大小的隐藏文件！\n";
}
extern "C" __declspec(dllexport) const char* funcHelps()
{
    return"CreatFile|int CreatFile(wchar_t* filePath, long fileSize)filePath传入文件的绝对路径（包括文件名和文件后缀），fileSize传入大小（注意单位为字节，不能超出1.9GB）；\n";
}