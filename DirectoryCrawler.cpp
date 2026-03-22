#include "DirectoryCrawler.hpp"
#include <cstddef>
#include <filesystem>
#include <algorithm>
#include <iterator>
#include <ranges>


DirectoryCrawler::DirectoryCrawler(std::string dirPathStr) {  
     if (std::filesystem::exists(dirPathStr)) {
    sourceDirectoryList.emplace_back(dirPathStr);
    sourceDirectory = std::filesystem::path(sourceDirectoryList.at(0));
     } else{ 
        throw std::filesystem::filesystem_error(
        "Directory does not exist!",
        std::make_error_code(std::errc::no_such_file_or_directory)
        );
    }
};


    //Returns std Directory_entry objects
int DirectoryCrawler::crawl(std::vector<std::filesystem::directory_entry>& OUT_ListOfEntries) {
    try {
        auto iter = std::filesystem::directory_iterator(sourceDirectory);
        std::ranges::copy(iter, std::back_inserter(OUT_ListOfEntries));
        return EXIT_SUCCESS;
    } catch (const std::filesystem::filesystem_error& e) {
        lastError = e.what();
        return EXIT_FAILURE;
    }
}
int DirectoryCrawler::crawl(std::vector<std::vector<std::filesystem::directory_entry>>& OUT_ListOfEntries) {
   // for (std::filesystem::path sourceDirectory : sourceDirectoryList){
   for (size_t i = 0; i < sourceDirectoryList.size(); ++i ){ 
   try {
        auto iter = std::filesystem::directory_iterator(sourceDirectory);
        std::ranges::copy(iter, std::back_inserter(OUT_ListOfEntries[i]));
     //   return EXIT_SUCCESS;
    } catch (const std::filesystem::filesystem_error& e) {
        lastError = e.what();
        return EXIT_FAILURE;
        };
    };
    return EXIT_SUCCESS;
};
// 1. Returned the filenames (e.g., "devilboy.obj")
int DirectoryCrawler::crawl(std::vector<std::string>& OUT_ListOfEntries) {
    try {
        auto view = std::filesystem::directory_iterator(sourceDirectory) 

                    | std::views::transform([](const auto& e) { 
                        return std::string{e.path().root_path() / e.path().filename().string()}; 
                    }
                );
        std::ranges::copy(view, std::back_inserter(OUT_ListOfEntries));
        return EXIT_SUCCESS;
    } catch (const std::filesystem::filesystem_error& e) {
        lastError = e.what();
        return EXIT_FAILURE;
    }
}

// 2. Returns recursive paths (Full relative paths)
int DirectoryCrawler::crawlRecursively(std::vector<std::string>& OUT_ListOfEntries) {
    try {
        auto iter = std::filesystem::recursive_directory_iterator(
            sourceDirectory, 
            std::filesystem::directory_options::skip_permission_denied
        );

        auto view = iter | std::views::transform([](const auto& e) { 
                        return e.path().string(); 
                    });

        std::ranges::copy(view, std::back_inserter(OUT_ListOfEntries));
        return EXIT_SUCCESS;
    } catch (const std::filesystem::filesystem_error& e) {
        lastError = e.what();
        return EXIT_FAILURE;
    }
}
// 3. Returns absolute paths
int DirectoryCrawler::crawlAbsolute(std::vector<std::string>& OUT_ListOfEntries) {
    try {
        auto view = std::filesystem::directory_iterator(sourceDirectory)
                    | std::views::transform([](const auto& e) {
                        // Ensure we return the absolute path
                        return std::filesystem::absolute(e.path()).string();
                    });

        std::ranges::copy(view, std::back_inserter(OUT_ListOfEntries));
        return EXIT_SUCCESS;
    } catch (const std::filesystem::filesystem_error& e) {
        lastError = e.what();
        return EXIT_FAILURE;
    }
}
int DirectoryCrawler::changeDirectory(std::string dirPathStr) {
    std::filesystem::path newPath(dirPathStr);
    if (!std::filesystem::exists(newPath)) {
        lastError = "Directory does not exist!";
        return EXIT_FAILURE;
    }
    // Move the local string into our member
    sourceDirectory = std::move(newPath); 
    return EXIT_SUCCESS;
}
int DirectoryCrawler::newDirectory(std::string dirPathStr) {
    std::filesystem::path newPath(dirPathStr);
    if (!std::filesystem::exists(newPath)) {
        lastError = "Directory does not exist!";
        return EXIT_FAILURE;
    }
    // Move the local string into our member
    sourceDirectory = std::move(newPath); 
    return EXIT_SUCCESS;
}