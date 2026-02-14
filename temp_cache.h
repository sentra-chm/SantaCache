// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include <chrono>
#include <mutex>
#include <vector>
#include <functional>

struct CacheEntry {
    std::string value;
    std::chrono::steady_clock::time_point expiry_time;
    std::chrono::steady_clock::time_point created_time;
    uint64_t access_count;
    std::chrono::steady_clock::time_point last_access_time;
    
    CacheEntry() = default;
    
    CacheEntry(const std::string& val, uint64_t ttl_seconds)
        : value(val), 
          expiry_time(std::chrono::steady_clock::now() + std::chrono::seconds(ttl_seconds)),
          created_time(std::chrono::steady_clock::now()),
          access_count(0),
          last_access_time(std::chrono::steady_clock::now()) {}
    
    bool is_expired() const {
        return std::chrono::steady_clock::now() > expiry_time;
    }
    
    void mark_accessed() {
        access_count++;
        last_access_time = std::chrono::steady_clock::now();
    }
    
    uint64_t get_age_seconds() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::seconds>(now - created_time).count();
    }
    
    uint64_t get_ttl_remaining_seconds() const {
        auto now = std::chrono::steady_clock::now();
        if (now >= expiry_time) return 0;
        return std::chrono::duration_cast<std::chrono::seconds>(expiry_time - now).count();
    }
};

struct CacheStats {
    size_t total_entries;
    size_t expired_entries;
    uint64_t total_accesses;
    uint64_t total_hits;
    uint64_t total_misses;
    double hit_rate;
};

struct CacheEntryInfo {
    std::string key;
    std::string value;
    uint64_t ttl_remaining;
    uint64_t age_seconds;
    uint64_t access_count;
    bool is_expired;
};

class SantaCache {
private:
    std::unordered_map<std::string, CacheEntry> cache_;
    mutable std::mutex mutex_;
    uint64_t total_accesses_;
    uint64_t total_hits_;
    
    void cleanup_expired();
    
public:
    SantaCache() : total_accesses_(0), total_hits_(0) {}
    ~SantaCache() = default;

    void set(const std::string& key, const std::string& value, uint64_t ttl_seconds);
    std::optional<std::string> get(const std::string& key);
    void delete_key(const std::string& key);
    void clear();
    
    bool exists(const std::string& key);
    uint64_t size();
    bool empty();
    
    uint64_t get_ttl_remaining(const std::string& key);
    void extend_ttl(const std::string& key, uint64_t additional_ttl_seconds);
    void set_ttl(const std::string& key, uint64_t new_ttl_seconds);
    
    void set_multiple(const std::vector<std::pair<std::string, std::string>>& key_values, uint64_t ttl_seconds);
    std::vector<std::string> get_multiple(const std::vector<std::string>& keys);
    void delete_multiple(const std::vector<std::string>& keys);

    std::vector<std::string> get_keys_by_prefix(const std::string& prefix);
    std::vector<std::string> get_keys_by_suffix(const std::string& suffix);
    void delete_by_prefix(const std::string& prefix);
    void delete_by_suffix(const std::string& suffix);

    CacheStats get_stats();
    std::vector<CacheEntryInfo> get_all_entries();
    CacheEntryInfo get_entry_info(const std::string& key);

    std::string get_or_set(const std::string& key, const std::string& default_value, uint64_t ttl_seconds);
    bool increment_counter(const std::string& key, uint64_t ttl_seconds);
    bool set_if_not_exists(const std::string& key, const std::string& value, uint64_t ttl_seconds);

    size_t cleanup_expired_entries();
    void cleanup_by_pattern(const std::string& pattern, std::function<bool(const std::string&)> matcher);
};
