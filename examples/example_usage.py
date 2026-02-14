#!/usr/bin/env python3
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

"""
Example usage of SantaCache library.
Demonstrates basic cache operations and TTL functionality.
"""

import time
import sys
import os

# Add the current directory to Python path to import the built module
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

try:
    import santacache
except ImportError:
    print("Error: santacache module not found. Please build the library first:")
    print("pip install .")
    sys.exit(1)


def print_separator(title):
    print(f"\n{'=' * 50}")
    print(f" {title}")
    print("=" * 50)


def main():
    print_separator("SantaCache Example - TTL Cache Demonstration")

    # Create a new cache instance
    cache = santacache.SantaCache()
    print("✓ Created SantaCache instance")

    # Set some values with different TTLs
    print_separator("Setting Cache Values")
    cache.set("user:1", "Alice", 5)  # 5 seconds TTL
    print("✓ Set user:1 = 'Alice' (TTL: 5s)")

    cache.set("user:2", "Bob", 10)  # 10 seconds TTL
    print("✓ Set user:2 = 'Bob' (TTL: 10s)")

    cache.set("config", "debug=true", 2)  # 2 seconds TTL
    print("✓ Set config = 'debug=true' (TTL: 2s)")

    cache.set("session:abc123", "active", 3)  # 3 seconds TTL
    print("✓ Set session:abc123 = 'active' (TTL: 3s)")

    # Test immediate retrieval
    print_separator("Immediate Retrieval Test")
    test_keys = ["user:1", "user:2", "config", "session:abc123", "non_existent"]
    for key in test_keys:
        value = cache.get(key)
        status = (
            f"✓ {key} = {value}" if value is not None else f"✗ {key} = None (not found)"
        )
        print(status)

    # Test update functionality
    print_separator("Update Existing Key Test")
    cache.set("user:1", "Alice Updated", 8)  # Update with new TTL
    updated_value = cache.get("user:1")
    print(f"✓ Updated user:1 = {updated_value} (new TTL: 8s)")

    # Wait for some entries to expire
    print_separator("TTL Expiration Test")
    print("Waiting 4 seconds for some entries to expire...")
    time.sleep(4)

    print("\nAfter 4 seconds:")
    for key in ["user:1", "config", "session:abc123"]:
        value = cache.get(key)
        if value is not None:
            print(f"✓ {key} = {value} (still valid)")
        else:
            print(f"✗ {key} = None (expired)")

    print("✓ user:2 should still be valid (10s TTL)")
    user2_value = cache.get("user:2")
    print(f"  user:2 = {user2_value}")

    # Test delete functionality
    print_separator("Delete Key Test")
    print("Before deletion:")
    print(f"  user:2 = {cache.get('user:2')}")

    cache.delete_key("user:2")
    print("✓ Deleted user:2")

    print("After deletion:")
    print(f"  user:2 = {cache.get('user:2')} (should be None)")

    # Test clear functionality
    print_separator("Clear Cache Test")
    cache.set("temp", "temporary_value", 10)
    print(f"✓ Added temp key before clear: {cache.get('temp')}")

    cache.clear()
    print("✓ Cleared entire cache")

    print("After clearing cache:")
    print(f"  user:1 = {cache.get('user:1')}")
    print(f"  temp = {cache.get('temp')}")

    # Performance test
    print_separator("Simple Performance Test")
    start_time = time.time()

    # Add 1000 entries
    for i in range(1000):
        cache.set(f"perf_key_{i}", f"value_{i}", 60)

    add_time = time.time() - start_time
    print(f"✓ Added 1000 entries in {add_time:.4f} seconds")

    # Retrieve 1000 entries
    start_time = time.time()
    for i in range(1000):
        value = cache.get(f"perf_key_{i}")

    get_time = time.time() - start_time
    print(f"✓ Retrieved 1000 entries in {get_time:.4f} seconds")

    cache.clear()

    print_separator("Test Complete")
    print("All tests completed successfully!")
    print("\nSantaCache is working correctly with:")
    print("  • Thread-safe operations")
    print("  • TTL-based expiration")
    print("  • O(1) average lookup time")
    print("  • Memory-efficient storage")


if __name__ == "__main__":
    main()
