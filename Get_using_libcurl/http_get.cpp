#include <iostream>
#include <string>
#include <curl/curl.h>

/*
 This callback is called by libcurl every time
 it receives a chunk of data from the network.
*/
size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t total_size = size * nmemb;

    std::string* response = static_cast<std::string*>(userp);
    response->append(static_cast<char*>(contents), total_size);

    return total_size;
}

int main()
{
    CURL* curl;
    CURLcode result;

    std::string response_data;

    // 1. Initialize libcurl
    curl = curl_easy_init();
    if (!curl) {
        std::cerr << "Failed to initialize curl\n";
        return 1;
    }

    // 2. Set the URL
    curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");

    // 3. Tell libcurl how to write received data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    // 4. Pass our string to the callback
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

    // 5. Perform the HTTP request
    result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
        std::cerr << "curl_easy_perform() failed: "
                  << curl_easy_strerror(result) << "\n";
    } else {
        // 6. Print response
        std::cout << response_data << "\n";
    }

    // 7. Cleanup
    curl_easy_cleanup(curl);

    return 0;
}
