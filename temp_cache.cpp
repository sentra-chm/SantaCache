// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "temp_cache.h"
#include <algorithm>

void SantaCache::cleanup_expired() {
    auto now = std::chrono::steady_clock::now();
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (it->second.is_expired()) {
            it = cache_.erase(it);
        } else {
            ++it;
        }
    }
}

void SantaCache::set(const std::string& key, const std::string& value, uint64_t ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    cache_[key] = CacheEntry(value, ttl_seconds);
}

std::optional<std::string> SantaCache::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    total_accesses_++;
    
    auto it = cache_.find(key);
    if (it == cache_.end()) {
        return std::nullopt;
    }
    
    if (it->second.is_expired()) {
        cache_.erase(it);
        return std::nullopt;
    }
    
    it->second.mark_accessed();
    total_hits_++;
    return it->second.value;
}

void SantaCache::delete_key(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    cache_.erase(key);
}

void SantaCache::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    cache_.clear();
    total_accesses_ = 0;
    total_hits_ = 0;
}

bool SantaCache::exists(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = cache_.find(key);
    if (it == cache_.end()) {
        return false;
    }
    
    if (it->second.is_expired()) {
        cache_.erase(it);
        return false;
    }
    
    return true;
}

uint64_t SantaCache::size() {
    std::lock_guard<std::mutex> lock(mutex_);
    cleanup_expired();
    return cache_.size();
}

bool SantaCache::empty() {
    std::lock_guard<std::mutex> lock(mutex_);
    cleanup_expired();
    return cache_.empty();
}

uint64_t SantaCache::get_ttl_remaining(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = cache_.find(key);
    if (it == cache_.end() || it->second.is_expired()) {
        return 0;
    }
    return it->second.get_ttl_remaining_seconds();
}

void SantaCache::extend_ttl(const std::string& key, uint64_t additional_ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = cache_.find(key);
    if (it != cache_.end() && !it->second.is_expired()) {
        it->second.expiry_time += std::chrono::seconds(additional_ttl_seconds);
    }
}

void SantaCache::set_ttl(const std::string& key, uint64_t new_ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = cache_.find(key);
    if (it != cache_.end() && !it->second.is_expired()) {
        it->second.expiry_time = std::chrono::steady_clock::now() + std::chrono::seconds(new_ttl_seconds);
    }
}

void SantaCache::set_multiple(const std::vector<std::pair<std::string, std::string>>& key_values, uint64_t ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& kv : key_values) {
        cache_[kv.first] = CacheEntry(kv.second, ttl_seconds);
    }
}

std::vector<std::string> SantaCache::get_multiple(const std::vector<std::string>& keys) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> results;
    results.reserve(keys.size());
    
    for (const auto& key : keys) {
        auto it = cache_.find(key);
        if (it != cache_.end() && !it->second.is_expired()) {
            it->second.mark_accessed();
            total_hits_++;
            results.push_back(it->second.value);
        } else {
            results.push_back("");
        }
        total_accesses_++;
    }
    
    return results;
}

void SantaCache::delete_multiple(const std::vector<std::string>& keys) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& key : keys) {
        cache_.erase(key);
    }
}

std::vector<std::string> SantaCache::get_keys_by_prefix(const std::string& prefix) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> keys;
    
    cleanup_expired();
    for (const auto& entry : cache_) {
        if (entry.first.substr(0, prefix.length()) == prefix) {
            keys.push_back(entry.first);
        }
    }
    
    return keys;
}

std::vector<std::string> SantaCache::get_keys_by_suffix(const std::string& suffix) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> keys;
    
    cleanup_expired();
    for (const auto& entry : cache_) {
        if (entry.first.length() >= suffix.length() && 
            entry.first.substr(entry.first.length() - suffix.length()) == suffix) {
            keys.push_back(entry.first);
        }
    }
    
    return keys;
}

void SantaCache::delete_by_prefix(const std::string& prefix) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (it->first.substr(0, prefix.length()) == prefix) {
            it = cache_.erase(it);
        } else {
            ++it;
        }
    }
}

void SantaCache::delete_by_suffix(const std::string& suffix) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (it->first.length() >= suffix.length() && 
            it->first.substr(it->first.length() - suffix.length()) == suffix) {
            it = cache_.erase(it);
        } else {
            ++it;
        }
    }
}

CacheStats SantaCache::get_stats() {
    std::lock_guard<std::mutex> lock(mutex_);
    cleanup_expired();
    
    CacheStats stats;
    stats.total_entries = cache_.size();
    stats.expired_entries = 0;
    stats.total_accesses = total_accesses_;
    stats.total_hits = total_hits_;
    stats.total_misses = total_accesses_ - total_hits_;
    stats.hit_rate = total_accesses_ > 0 ? 
        static_cast<double>(total_hits_) / total_accesses_ : 0.0;
    
    return stats;
}

std::vector<CacheEntryInfo> SantaCache::get_all_entries() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<CacheEntryInfo> entries;
    
    cleanup_expired();
    for (const auto& entry : cache_) {
        CacheEntryInfo info;
        info.key = entry.first;
        info.value = entry.second.value;
        info.ttl_remaining = entry.second.get_ttl_remaining_seconds();
        info.age_seconds = entry.second.get_age_seconds();
        info.access_count = entry.second.access_count;
        info.is_expired = entry.second.is_expired();
        entries.push_back(info);
    }
    
    return entries;
}

CacheEntryInfo SantaCache::get_entry_info(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    CacheEntryInfo info;
    
    auto it = cache_.find(key);
    if (it == cache_.end() || it->second.is_expired()) {
        info.is_expired = true;
        return info;
    }
    
    info.key = key;
    info.value = it->second.value;
    info.ttl_remaining = it->second.get_ttl_remaining_seconds();
    info.age_seconds = it->second.get_age_seconds();
    info.access_count = it->second.access_count;
    info.is_expired = false;
    
    return info;
}

std::string SantaCache::get_or_set(const std::string& key, const std::string& default_value, uint64_t ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    total_accesses_++;
    
    auto it = cache_.find(key);
    if (it != cache_.end() && !it->second.is_expired()) {
        it->second.mark_accessed();
        total_hits_++;
        return it->second.value;
    }
    
    cache_[key] = CacheEntry(default_value, ttl_seconds);
    return default_value;
}

bool SantaCache::increment_counter(const std::string& key, uint64_t ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = cache_.find(key);
    if (it != cache_.end() && !it->second.is_expired()) {
        try {
            uint64_t count = std::stoull(it->second.value);
            it->second.value = std::to_string(count + 1);
            it->second.mark_accessed();
            return true;
        } catch (...) {
            return false;
        }
    }
    
    cache_[key] = CacheEntry("1", ttl_seconds);
    return true;
}

bool SantaCache::set_if_not_exists(const std::string& key, const std::string& value, uint64_t ttl_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = cache_.find(key);
    if (it != cache_.end() && !it->second.is_expired()) {
        return false;
    }
    
    cache_[key] = CacheEntry(value, ttl_seconds);
    return true;
}

size_t SantaCache::cleanup_expired_entries() {
    std::lock_guard<std::mutex> lock(mutex_);
    size_t initial_size = cache_.size();
    cleanup_expired();
    return initial_size - cache_.size();
}

void SantaCache::cleanup_by_pattern(const std::string& pattern, std::function<bool(const std::string&)> matcher) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (matcher(it->first)) {
            it = cache_.erase(it);
        } else {
            ++it;
        }
    }
}
