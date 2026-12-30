#include <iostream>
#include <string>
#include <filesystem>
#include <chrono>
#include <time.h>
#include <string.h>

std::string MyGetExtensionName(const std::string &str);
std::string MyRemoveExtensionName(const std::string &str);

int main(int argc, char **argv)
{
    if (argc<2)
    {
    	std::cout<<"输入目标目录!"<<std::endl;
    	return -1;
    }

    std::string targetDirectory = argv[1];

    if (!std::filesystem::exists(targetDirectory) || !std::filesystem::is_directory(targetDirectory))
    {
        std::cout << "错误的目录!" << std::endl << std::endl;
        return -1;
    }

    int searchFiles = 0, searchDirectory = 0, renamFiles = 0;
    for (std::filesystem::recursive_directory_iterator recursive_iter = std::filesystem::recursive_directory_iterator(targetDirectory); recursive_iter != std::filesystem::end(recursive_iter); ++recursive_iter)
    {
        if (recursive_iter->is_directory())
        {
            std::cout << "跳过目录：" << recursive_iter->path().string() << std::endl << std::endl;
            ++searchDirectory;
            continue;
        }

        std::filesystem::file_time_type time = recursive_iter->last_write_time();

        std::chrono::system_clock::time_point sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(time - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now());
        time_t timeStamp = std::chrono::system_clock::to_time_t(sctp);

        struct tm timeStruct = *localtime(&timeStamp);
        char timeCStr[1024] = { 0 };
        strftime(timeCStr, 1024, "%Y_%m_%d_%H_%M_%S", &timeStruct);

        std::filesystem::path originalPath = std::filesystem::absolute(recursive_iter->path());
        std::string originalFilename = recursive_iter->path().filename().string();
        std::string originalTuoName = MyGetExtensionName(recursive_iter->path().filename().string());
        std::filesystem::path renamePath = std::filesystem::absolute(recursive_iter->path().parent_path()) / (timeCStr + ("_" + std::to_string(timeStamp)) + "_" + MyRemoveExtensionName(originalFilename) + originalTuoName);

        std::cout << "源文件路径:" << originalPath.string() << std::endl;
        std::cout << "时间戳:" << timeCStr << std::endl;
        std::cout << "新文件路径:" << renamePath.string() << std::endl;

        if (argc > 2 && !strcmp(argv[2], "-s"))
            ;
        else
        {
            std::error_code errorCodeRename;
            std::filesystem::rename(originalPath, renamePath, errorCodeRename);
            if (errorCodeRename)
                std::cout << "重命名失败! 从" << originalPath << " 到 " << renamePath << std::endl;
            else
            {
                std::cout << originalPath << " 更名为\n " << renamePath << std::endl;
                ++renamFiles;
            }
        }

        std::cout << std::endl;

        ++searchFiles;
    }
    std::cout << "总查找文件数: " << searchFiles << std::endl;
    std::cout << "总查找目录数 : " << searchDirectory << std::endl;
    std::cout << "重命名文件数 : " << renamFiles << std::endl;

    return 0;
}

std::string MyGetExtensionName(const std::string &str)
{
    std::string result;
    for (std::string::const_reverse_iterator iter = str.crbegin(); iter != str.crend(); ++iter)
    {
        result.insert(result.begin(), *iter);
        if (*iter == '.')
            break;
    }
    return result;
}
std::string MyRemoveExtensionName(const std::string &str)
{
    std::string result;
    for (std::string::const_iterator iter = str.cbegin(); iter != str.cend(); ++iter)
    {
        if (*iter != '.')
            result += *iter;
        else
            break;
    }
    return result;
}
