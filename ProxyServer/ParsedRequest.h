#pragma once
#ifndef PARSED_REQUEST_H
#define PARSED_REQUEST_H

#include <string>
#include <unordered_map>
#include <optional>

class ParsedRequest {
public:
    // Throws an exception if parsing fails
    ParsedRequest(const std::string& request_string);

    std::string get_method() const;
    std::string get_host() const;
    std::string get_port() const;
    std::string get_path() const;
    std::string get_version() const;
    std::optional<std::string> get_header(const std::string& key) const;

    std::string get_request_line() const;
    std::string get_headers_as_string() const;

private:
    void parse(const std::string& request_string);

    std::string method_;
    std::string host_;
    std::string port_;
    std::string path_;
    std::string version_;
    std::unordered_map<std::string, std::string> headers_;
};

#endif // PARSED_REQUEST_H