// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "temp_cache.h"
#include <iomanip>
#include <pybind11/functional.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <sstream>

namespace py = pybind11;

PYBIND11_MODULE(_santacache, m) {
  m.doc() = "A thread-safe TTL cache implementation with advanced features";

  py::class_<CacheStats>(m, "CacheStats")
      .def(py::init<>())
      .def_readonly("total_entries", &CacheStats::total_entries)
      .def_readonly("expired_entries", &CacheStats::expired_entries)
      .def_readonly("total_accesses", &CacheStats::total_accesses)
      .def_readonly("total_hits", &CacheStats::total_hits)
      .def_readonly("total_misses", &CacheStats::total_misses)
      .def_readonly("hit_rate", &CacheStats::hit_rate)
      .def("__repr__", [](const CacheStats &stats) {
        std::ostringstream oss;
        oss << "CacheStats(entries=" << stats.total_entries
            << ", hit_rate=" << std::fixed << std::setprecision(2)
            << (stats.hit_rate * 100) << "%)";
        return oss.str();
      });

  py::class_<CacheEntryInfo>(m, "CacheEntryInfo")
      .def(py::init<>())
      .def_readonly("key", &CacheEntryInfo::key)
      .def_readonly("value", &CacheEntryInfo::value)
      .def_readonly("ttl_remaining", &CacheEntryInfo::ttl_remaining)
      .def_readonly("age_seconds", &CacheEntryInfo::age_seconds)
      .def_readonly("access_count", &CacheEntryInfo::access_count)
      .def_readonly("is_expired", &CacheEntryInfo::is_expired)
      .def("__repr__", [](const CacheEntryInfo &info) {
        std::ostringstream oss;
        oss << "CacheEntryInfo(key='" << info.key
            << "', ttl=" << info.ttl_remaining << "s"
            << ", accesses=" << info.access_count << ")";
        return oss.str();
      });

  py::class_<SantaCache>(m, "SantaCache")
      .def(py::init<>())

      // Basic operations
      .def("set", &SantaCache::set, py::arg("key"), py::arg("value"),
           py::arg("ttl_seconds"), "Set a key-value pair with TTL in seconds")
      .def("get", &SantaCache::get, py::arg("key"),
           "Get value by key, returns None if expired or not found")
      .def("delete_key", &SantaCache::delete_key, py::arg("key"),
           "Delete a specific key from cache")
      .def("clear", &SantaCache::clear, "Clear all entries from cache")

      // Advanced operations
      .def("exists", &SantaCache::exists, py::arg("key"),
           "Check if key exists and is not expired")
      .def("size", &SantaCache::size, "Get number of valid entries in cache")
      .def("empty", &SantaCache::empty, "Check if cache is empty")

      // TTL operations
      .def("get_ttl_remaining", &SantaCache::get_ttl_remaining, py::arg("key"),
           "Get remaining TTL in seconds for a key")
      .def("extend_ttl", &SantaCache::extend_ttl, py::arg("key"),
           py::arg("additional_ttl_seconds"), "Extend TTL of existing key")
      .def("set_ttl", &SantaCache::set_ttl, py::arg("key"),
           py::arg("new_ttl_seconds"), "Set new TTL for existing key")

      // Batch operations
      .def("set_multiple", &SantaCache::set_multiple, py::arg("key_values"),
           py::arg("ttl_seconds"), "Set multiple key-value pairs with same TTL")
      .def("get_multiple", &SantaCache::get_multiple, py::arg("keys"),
           "Get multiple values by keys")
      .def("delete_multiple", &SantaCache::delete_multiple, py::arg("keys"),
           "Delete multiple keys")

      // Pattern-based operations (for bots)
      .def("get_keys_by_prefix", &SantaCache::get_keys_by_prefix,
           py::arg("prefix"), "Get all keys that start with given prefix")
      .def("get_keys_by_suffix", &SantaCache::get_keys_by_suffix,
           py::arg("suffix"), "Get all keys that end with given suffix")
      .def("delete_by_prefix", &SantaCache::delete_by_prefix, py::arg("prefix"),
           "Delete all keys that start with given prefix")
      .def("delete_by_suffix", &SantaCache::delete_by_suffix, py::arg("suffix"),
           "Delete all keys that end with given suffix")

      // Statistics and monitoring
      .def("get_stats", &SantaCache::get_stats, "Get cache statistics")
      .def("get_all_entries", &SantaCache::get_all_entries,
           "Get information about all cache entries")
      .def("get_entry_info", &SantaCache::get_entry_info, py::arg("key"),
           "Get detailed information about a specific entry")

      // Utility operations for bots
      .def("get_or_set", &SantaCache::get_or_set, py::arg("key"),
           py::arg("default_value"), py::arg("ttl_seconds"),
           "Get value or set default if not exists")
      .def("increment_counter", &SantaCache::increment_counter, py::arg("key"),
           py::arg("ttl_seconds"), "Increment a counter stored as string")
      .def("set_if_not_exists", &SantaCache::set_if_not_exists, py::arg("key"),
           py::arg("value"), py::arg("ttl_seconds"),
           "Set value only if key doesn't exist")

      // Cleanup operations
      .def("cleanup_expired_entries", &SantaCache::cleanup_expired_entries,
           "Manually cleanup expired entries and return count removed")
      .def("cleanup_by_pattern", &SantaCache::cleanup_by_pattern,
           py::arg("pattern"), py::arg("matcher"),
           "Cleanup entries matching custom pattern");
}
