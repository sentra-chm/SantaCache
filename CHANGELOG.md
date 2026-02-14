# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.0] - 2024-02-14

### Added

- Initial release of SantaCache
- High-performance thread-safe TTL cache implementation
- Python bindings via pybind11
- Basic cache operations (set, get, delete, clear)
- Advanced TTL management (extend, set, check remaining)
- Batch operations for improved performance
- Pattern-based operations (prefix/suffix matching)
- Utility functions for bot development
- Statistics and monitoring capabilities
- Comprehensive documentation
- Bot integration examples
- Performance benchmarking tools

### Features

- **Thread Safety**: Full thread-safe implementation using std::mutex
- **TTL Support**: Automatic expiration with configurable time-to-live
- **Pattern Operations**: Prefix/suffix matching for bot-friendly data management
- **Batch Processing**: Set/get/delete multiple items efficiently
- **Statistics**: Hit rate tracking and performance monitoring
- **Memory Efficient**: O(1) operations with minimal overhead
- **Cross-Platform**: Works on Linux, macOS, and Windows
- **Python 3.6+**: Support for modern Python versions

### API Overview

- `SantaCache()` - Main cache class
- `set(key, value, ttl_seconds)` - Store value with TTL
- `get(key)` - Retrieve value (None if expired)
- `exists(key)` - Check if key exists and is valid
- `delete_key(key)` - Remove specific key
- `clear()` - Remove all entries
- `size()` - Get number of valid entries
- `empty()` - Check if cache is empty
- `get_ttl_remaining(key)` - Get remaining TTL
- `extend_ttl(key, additional_seconds)` - Extend TTL
- `set_ttl(key, new_ttl_seconds)` - Set new TTL
- `set_multiple(key_values, ttl_seconds)` - Batch set
- `get_multiple(keys)` - Batch get
- `delete_multiple(keys)` - Batch delete
- `get_keys_by_prefix(prefix)` - Find keys by prefix
- `get_keys_by_suffix(suffix)` - Find keys by suffix
- `delete_by_prefix(prefix)` - Delete by prefix
- `delete_by_suffix(suffix)` - Delete by suffix
- `get_or_set(key, default_value, ttl_seconds)` - Get or set default
- `increment_counter(key, ttl_seconds)` - Increment counter
- `set_if_not_exists(key, value, ttl_seconds)` - Conditional set
- `get_stats()` - Get cache statistics
- `get_all_entries()` - Get all entry information
- `get_entry_info(key)` - Get detailed entry info
- `cleanup_expired_entries()` - Manual cleanup
- `cleanup_by_pattern(pattern, matcher)` - Custom cleanup

### Documentation

- Comprehensive README with installation and usage examples
- Full API documentation with examples
- Bot integration guide with Discord/Telegram examples
- Performance optimization guide
- Benchmarking tools and monitoring examples

### Examples

- Basic usage demonstration
- Advanced features showcase
- Discord bot integration
- Telegram bot integration
- Performance benchmarking
- Memory usage analysis

### Installation

- Support for pip installation from git repository
- Development installation options
- CMake build system alternative
- Cross-platform compatibility

## [Unreleased]

### Planned

- Redis backend option
- LRU eviction policies
- Compression support
- Async Python API
- More comprehensive test suite
- PyPI package release
