//-----------------------------------------------------------------------------------
// Program   : OwlHttpClient.h
//
// Doel      : Implementation for the OwlHttpClient class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlHttpClient

#include <Owl.h>

#ifdef _WIN32
#   ifdef MOUSE_MOVED
#       undef MOUSE_MOVED
#   endif
#   include <windows.h>
#   include <winhttp.h>
#   include <vector>
#   pragma comment(lib, "winhttp.lib")
#else
#   include <curl/curl.h>
#endif

using namespace owl;

//-----------------------------------------------------------------------------------
namespace
{
#ifdef _WIN32
    std::wstring utf8ToWide(const std::string& text)
    {
        if (text.empty())
        {
            return L"";
        }
        int needed = MultiByteToWideChar(CP_UTF8, 0, text.data(),
            static_cast<int>(text.size()), nullptr, 0);
        std::wstring result(static_cast<size_t>(needed), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, text.data(),
            static_cast<int>(text.size()), &result[0], needed);
        return result;
    }
#else
    size_t writeCallback(char* ptr, size_t size, size_t nmemb, void* userdata)
    {
        size_t total = size * nmemb;
        std::string* out = static_cast<std::string*>(userdata);
        out->append(ptr, total);
        return total;
    }
#endif
}

//-----------------------------------------------------------------------------------
OwlHttpClient::OwlHttpClient(int timeoutMs)
    : timeoutMs(timeoutMs)
{
}

//-----------------------------------------------------------------------------------
OwlHttpClient::~OwlHttpClient()
{
}

//-----------------------------------------------------------------------------------
void OwlHttpClient::setTimeout(int ms)
{
    timeoutMs = ms;
}

//-----------------------------------------------------------------------------------
void OwlHttpClient::setHeader(const std::string& name, const std::string& value)
{
    defaultHeaders[name] = value;
}

//-----------------------------------------------------------------------------------
void OwlHttpClient::setBearerToken(const std::string& token)
{
    defaultHeaders["Authorization"] = "Bearer " + token;
}

//-----------------------------------------------------------------------------------
OwlHttpResponse OwlHttpClient::get(const std::string& url) const
{
    return request("GET", url, "", "");
}

//-----------------------------------------------------------------------------------
OwlHttpResponse OwlHttpClient::post(const std::string& url,
    const std::string& body,
    const std::string& contentType) const
{
    return request("POST", url, body, contentType);
}

//-----------------------------------------------------------------------------------
OwlHttpResponse OwlHttpClient::request(const std::string& method,
    const std::string& url,
    const std::string& body,
    const std::string& contentType) const
{
    OwlHttpResponse resp;

#ifdef _WIN32
    std::wstring wUrl = utf8ToWide(url);
    URL_COMPONENTS parts{};
    parts.dwStructSize = sizeof(parts);
    parts.dwSchemeLength = static_cast<DWORD>(-1);
    parts.dwHostNameLength = static_cast<DWORD>(-1);
    parts.dwUrlPathLength = static_cast<DWORD>(-1);
    parts.dwExtraInfoLength = static_cast<DWORD>(-1);

    if (!WinHttpCrackUrl(wUrl.c_str(), static_cast<DWORD>(wUrl.size()), 0, &parts))
    {
        resp.error = "Ongeldige URL: " + url;
        return resp;
    }

    std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
    std::wstring path(parts.lpszUrlPath, parts.dwUrlPathLength);
    if (parts.dwExtraInfoLength > 0)
    {
        path.append(parts.lpszExtraInfo, parts.dwExtraInfoLength);
    }

    HINTERNET session = WinHttpOpen(L"OwlHttpClient/1.0",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session)
    {
        resp.error = "WinHttpOpen mislukt";
        return resp;
    }

    WinHttpSetTimeouts(session, timeoutMs, timeoutMs, timeoutMs, timeoutMs);

    HINTERNET connect = WinHttpConnect(session, host.c_str(), parts.nPort, 0);
    if (!connect)
    {
        resp.error = "Verbinding mislukt met host";
        WinHttpCloseHandle(session);
        return resp;
    }

    DWORD flags = (parts.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    std::wstring wMethod = utf8ToWide(method);
    HINTERNET req = WinHttpOpenRequest(connect, wMethod.c_str(), path.c_str(),
        nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!req)
    {
        resp.error = "WinHttpOpenRequest mislukt";
        WinHttpCloseHandle(connect);
        WinHttpCloseHandle(session);
        return resp;
    }

    std::wstring headers = L"Accept: application/json\r\n";
    if (!contentType.empty())
    {
        headers += L"Content-Type: " + utf8ToWide(contentType) + L"\r\n";
    }
    for (const auto& kv : defaultHeaders)
    {
        headers += utf8ToWide(kv.first + ": " + kv.second) + L"\r\n";
    }

    LPVOID bodyPtr = body.empty() ? WINHTTP_NO_REQUEST_DATA
        : const_cast<char*>(body.data());
    DWORD bodyLen = static_cast<DWORD>(body.size());

    BOOL sent = WinHttpSendRequest(req, headers.c_str(),
        static_cast<DWORD>(headers.size()),
        bodyPtr, bodyLen, bodyLen, 0);
    if (sent && WinHttpReceiveResponse(req, nullptr))
    {
        DWORD status = 0;
        DWORD statusSize = sizeof(status);
        WinHttpQueryHeaders(req,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX,
            &status, &statusSize, WINHTTP_NO_HEADER_INDEX);
        resp.statusCode = static_cast<int>(status);

        DWORD avail = 0;
        while (WinHttpQueryDataAvailable(req, &avail) && avail > 0)
        {
            std::vector<char> chunk(avail);
            DWORD read = 0;
            if (WinHttpReadData(req, chunk.data(), avail, &read) && read > 0)
            {
                resp.body.append(chunk.data(), read);
            }
        }
    } else
    {
        resp.error = "HTTP-aanroep mislukt (WinHTTP fout "
            + std::to_string(GetLastError()) + ")";
    }

    WinHttpCloseHandle(req);
    WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
#else
    CURL* curl = curl_easy_init();
    if (!curl)
    {
        resp.error = "curl_easy_init mislukt";
        return resp;
    }

    struct curl_slist* headerList = nullptr;
    headerList = curl_slist_append(headerList, "Accept: application/json");
    if (!contentType.empty())
    {
        std::string ct = "Content-Type: " + contentType;
        headerList = curl_slist_append(headerList, ct.c_str());
    }
    for (const auto& kv : defaultHeaders)
    {
        std::string line = kv.first + ": " + kv.second;
        headerList = curl_slist_append(headerList, line.c_str());
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, static_cast<long>(timeoutMs));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp.body);

    if (method == "POST")
    {
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.data());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(body.size()));
    }

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        resp.error = curl_easy_strerror(res);
    } else
    {
        long code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
        resp.statusCode = static_cast<int>(code);
    }

    curl_slist_free_all(headerList);
    curl_easy_cleanup(curl);
#endif

    return resp;
}
