//-----------------------------------------------------------------------------------
// Program   : OwlHttpClient.h
//
// Doel      : Interface for the OwlHttpClient class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlHttpClient) && !defined(__OwlHttpClient)
#define __OwlHttpClient

#include <map>
#include <string>

namespace owl
{
    struct OwlHttpResponse
    {
        int statusCode = 0;
        std::string body;
        std::string error;

        bool ok() const
        {
            return error.empty() && statusCode >= 200 && statusCode < 300;
        }
    };

    class OwlHttpClient
    {
    public:
        OwlHttpClient(int timeoutMs = 10000);
        ~OwlHttpClient();

        void setTimeout(int timeoutMs);
        void setHeader(const std::string& name, const std::string& value);
        void setBearerToken(const std::string& token);

        OwlHttpResponse get(const std::string& url) const;
        OwlHttpResponse post(const std::string& url,
            const std::string& body,
            const std::string& contentType = "application/json") const;

    private:
        OwlHttpResponse request(const std::string& method,
            const std::string& url,
            const std::string& body,
            const std::string& contentType) const;

        int timeoutMs;
        std::map<std::string, std::string> defaultHeaders;
    };
}

#endif
