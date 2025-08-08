#pragma once
#include "ParsedRequest.h"
#include <sstream>
#include <stdexcept>
#include <vector>

// Helper function to split a string
std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

ParsedRequest::ParsedRequest(const std::string& request_string) {
    try {
        parse(request_string);
    }
    catch (...) {
        throw std::runtime_error("Failed to parse HTTP request.");
    }
}

void ParsedRequest::parse(const std::string& request_string) {
    std::istringstream request_stream(request_string);
    std::string line;

    // 1. Parse Request Line
    std::getline(request_stream, line);
    std::istringstream request_line_stream(line);
    std::string url;
    request_line_stream >> method_ >> url >> version_;

    // A very basic URL parser
    if (url.rfind("http://", 0) == 0) {
        url = url.substr(7);
    }
    size_t first_slash = url.find('/');
    std::string host_port = url.substr(0, first_slash);
    path_ = url.substr(first_slash);

    size_t colon = host_port.find(':');
    if (colon != std::string::npos) {
        host_ = host_port.substr(0, colon);
        port_ = host_port.substr(colon + 1);
    }
    else {
        host_ = host_port;
        port_ = "80"; // Default HTTP port
    }

    // 2. Parse Headers
    while (std::getline(request_stream, line) && line != "\r") {
        size_t colon_pos = line.find(':');
        if (colon_pos != std::string::npos) {
            std::string key = line.substr(0, colon_pos);
            std::string value = line.substr(colon_pos + 2); // Skip ": "
            // Remove trailing \r
            if (!value.empty() && value.back() == '\r') {
                value.pop_back();
            }
            headers_[key] = value;
        }
    }
}


// --- Getter Implementations ---

std::string ParsedRequest::get_method() const { return method_; }
std::string ParsedRequest::get_host() const { return host_; }
std::string ParsedRequest::get_port() const { return port_; }
std::string ParsedRequest::get_path() const { return path_; }
std::string ParsedRequest::get_version() const { return version_; }

std::optional<std::string> ParsedRequest::get_header(const std::string& key) const {
    auto it = headers_.find(key);
    if (it != headers_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::string ParsedRequest::get_request_line() const {
    return method_ + " " + path_ + " " + version_ + "\r\n";
}

std::string ParsedRequest::get_headers_as_string() const {
    std::string result;
    for (const auto& pair : headers_) {
        result += pair.first + ": " + pair.second + "\r\n";
    }
    return result;
}