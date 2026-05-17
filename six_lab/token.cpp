// close
#include <iostream>
#include <thread>
#include <chrono>

void file_downloader(std::stop_token stop_token, const std::string& filename, int file_size_mb) {
    std::cout << "Starting download of " << filename << " (" << file_size_mb << " MB)" << std::endl;

    for (int downloaded = 0; downloaded <= file_size_mb; ++downloaded) {
        if (stop_token.stop_requested()) {
            std::cout << "\nDownload of " << filename << " cancelled at "
                << downloaded << " MB" << std::endl;
            return;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        std::cout << "\rDownload progress: " << downloaded << "/" << file_size_mb << " MB" << std::flush;
    }

    std::cout << "\nDownload of " << filename << " completed successfully!" << std::endl;
}

int main() {
    std::jthread downloader(file_downloader, "large_file.zip", 100);


    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    char choice;
    std::cout << "\nDo you want to cancel the download? (y/n): ";
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        std::cout << "Requesting download cancellation..." << std::endl;
        downloader.request_stop();
    }

    return 0;
}