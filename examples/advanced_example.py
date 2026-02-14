#!/usr/bin/env python3
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

"""
Advanced SantaCache example demonstrating bot-friendly features and extended functionality.
"""

import time
import sys
import os
import random
import string

# Add the current directory to Python path to import the built module
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

try:
    import santacache
except ImportError:
    print("Error: santacache module not found. Please build the library first:")
    print("pip install .")
    sys.exit(1)


def print_separator(title):
    print(f"\n{'=' * 60}")
    print(f" {title}")
    print("=" * 60)


def generate_random_string(length=8):
    return "".join(random.choices(string.ascii_letters + string.digits, k=length))


def main():
    print_separator("SantaCache Advanced Features Demo")

    cache = santacache.SantaCache()
    print("✓ Created SantaCache instance")

    # Basic operations review
    print_separator("1. Basic Operations Review")
    cache.set("user:alice", "Alice Smith", 10)
    cache.set("user:bob", "Bob Johnson", 15)
    print("✓ Set user data")

    print(f"✓ user:alice = {cache.get('user:alice')}")
    print(f"✓ user:bob = {cache.get('user:bob')}")
    print(f"✓ Cache size: {cache.size()}")
    print(f"✓ Cache empty: {cache.empty()}")

    # Advanced TTL operations
    print_separator("2. Advanced TTL Operations")
    cache.set("session:temp", "temp_data", 5)
    print("✓ Set session:temp with 5s TTL")
    print(f"✓ TTL remaining: {cache.get_ttl_remaining('session:temp')}s")

    cache.extend_ttl("session:temp", 10)
    print("✓ Extended TTL by 10s")
    print(f"✓ New TTL remaining: {cache.get_ttl_remaining('session:temp')}s")

    cache.set_ttl("session:temp", 3)
    print("✓ Set TTL to 3s")
    print(f"✓ TTL remaining: {cache.get_ttl_remaining('session:temp')}s")

    # Batch operations
    print_separator("3. Batch Operations")
    batch_data = [
        ("product:1", "Laptop"),
        ("product:2", "Mouse"),
        ("product:3", "Keyboard"),
        ("product:4", "Monitor"),
    ]
    cache.set_multiple(batch_data, 20)
    print("✓ Set 4 products in batch")

    batch_keys = ["product:1", "product:2", "product:5"]
    batch_results = cache.get_multiple(batch_keys)
    print(f"✓ Batch get results: {batch_results}")

    cache.delete_multiple(["product:1", "product:3"])
    print("✓ Deleted product:1 and product:3")
    print(f"✓ Cache size after batch delete: {cache.size()}")

    # Pattern-based operations (perfect for bots)
    print_separator("4. Pattern-Based Operations (Bot Features)")

    # Add bot-related data
    bot_data = [
        ("bot:user:123:state", "active"),
        ("bot:user:456:state", "idle"),
        ("bot:user:789:state", "active"),
        ("bot:config:debug", "true"),
        ("bot:config:timeout", "30"),
        ("bot:session:abc123", "valid"),
        ("bot:session:def456", "expired"),
    ]
    cache.set_multiple(bot_data, 30)
    print("✓ Added bot-related data")

    # Prefix operations
    user_keys = cache.get_keys_by_prefix("bot:user:")
    print(f"✓ Keys with prefix 'bot:user:': {user_keys}")

    config_keys = cache.get_keys_by_prefix("bot:config:")
    print(f"✓ Keys with prefix 'bot:config:': {config_keys}")

    # Suffix operations
    state_keys = cache.get_keys_by_suffix(":state")
    print(f"✓ Keys ending with ':state': {state_keys}")

    session_keys = cache.get_keys_by_suffix(":123")
    print(f"✓ Keys ending with ':123': {session_keys}")

    # Delete by patterns
    cache.delete_by_prefix("bot:config:")
    print("✓ Deleted all bot:config: keys")

    cache.delete_by_suffix(":expired")
    print("✓ Deleted all expired session keys")

    print(f"✓ Cache size after pattern deletions: {cache.size()}")

    # Utility operations for bots
    print_separator("5. Utility Operations for Bots")

    # get_or_set - perfect for caching expensive operations
    user_config = cache.get_or_set(
        "user:alice:config", '{"theme":"dark","lang":"en"}', 60
    )
    print(f"✓ Get or set user config: {user_config}")

    # Check if it was cached
    user_config2 = cache.get_or_set(
        "user:alice:config", '{"theme":"light","lang":"fr"}', 60
    )
    print(f"✓ Second call (should be same): {user_config2}")

    # set_if_not_exists - for initialization
    success1 = cache.set_if_not_exists("init:flag", "initialized", 300)
    print(f"✓ First set_if_not_exists: {success1}")

    success2 = cache.set_if_not_exists("init:flag", "reinitialized", 300)
    print(f"✓ Second set_if_not_exists: {success2}")

    # increment_counter - for rate limiting and statistics
    cache.increment_counter("api:calls:alice", 60)
    cache.increment_counter("api:calls:alice", 60)
    cache.increment_counter("api:calls:alice", 60)
    print("✓ Incremented API call counter 3 times")
    print(f"✓ Current counter value: {cache.get('api:calls:alice')}")

    # Statistics and monitoring
    print_separator("6. Statistics and Monitoring")

    # Get cache statistics
    stats = cache.get_stats()
    print(f"✓ Total entries: {stats.total_entries}")
    print(f"✓ Total accesses: {stats.total_accesses}")
    print(f"✓ Total hits: {stats.total_hits}")
    print(f"✓ Total misses: {stats.total_misses}")
    print(f"✓ Hit rate: {stats.hit_rate:.2%}")

    # Get detailed entry information
    entry_info = cache.get_entry_info("user:alice")
    print("✓ Entry info for user:alice:")
    print(f"    Key: {entry_info.key}")
    print(f"    Value: {entry_info.value}")
    print(f"    TTL remaining: {entry_info.ttl_remaining}s")
    print(f"    Age: {entry_info.age_seconds}s")
    print(f"    Access count: {entry_info.access_count}")
    print(f"    Is expired: {entry_info.is_expired}")

    # Get all entries information
    all_entries = cache.get_all_entries()
    print(f"✓ Total entries info: {len(all_entries)}")
    for entry in all_entries[:3]:  # Show first 3
        print(f"    {entry.key} -> {entry.value} (TTL: {entry_info.ttl_remaining}s)")

    # Cleanup operations
    print_separator("7. Cleanup Operations")

    # Add some entries that will expire
    cache.set("temp:1", "temp1", 1)
    cache.set("temp:2", "temp2", 1)
    cache.set("temp:3", "temp3", 1)
    print("✓ Added temporary entries with 1s TTL")

    print("Waiting 2 seconds for entries to expire...")
    time.sleep(2)

    # Manual cleanup
    cleaned_count = cache.cleanup_expired_entries()
    print(f"✓ Cleaned up {cleaned_count} expired entries")

    # Custom pattern cleanup
    cache.set("cleanup:test1", "value1", 60)
    cache.set("cleanup:test2", "value2", 60)
    cache.set("keep:test3", "value3", 60)

    def cleanup_matcher(key):
        return key.startswith("cleanup:")

    cache.cleanup_by_pattern("cleanup:*", cleanup_matcher)
    print("✓ Cleaned up entries matching 'cleanup:*' pattern")

    print(f"✓ Final cache size: {cache.size()}")

    # Bot scenario simulation
    print_separator("8. Bot Scenario Simulation")

    # Simulate a Discord/Telegram bot storing user states
    def simulate_bot_user_states():
        bot_cache = santacache.SantaCache()

        # Simulate users joining and leaving
        users = ["alice", "bob", "charlie", "diana", "eve"]

        for user in users:
            state = random.choice(["active", "idle", "away", "offline"])
            last_seen = int(time.time())
            bot_cache.set(f"bot:user:{user}:state", state, 300)  # 5 min TTL
            bot_cache.set(f"bot:user:{user}:last_seen", str(last_seen), 300)
            bot_cache.increment_counter(f"bot:user:{user}:messages", 3600)  # 1 hour TTL

        print("✓ Simulated bot user states")

        # Get all active users
        active_user_keys = bot_cache.get_keys_by_suffix(":state")
        active_users = []
        for key in active_user_keys:
            user_id = key.split(":")[2]
            state = bot_cache.get(key)
            if state == "active":
                active_users.append(user_id)

        print(f"✓ Currently active users: {active_users}")

        # Get user statistics
        stats = bot_cache.get_stats()
        print(
            f"✓ Bot cache stats: {stats.total_entries} entries, {stats.hit_rate:.1%} hit rate"
        )

        # Cleanup inactive users (older than 10 minutes simulation)
        current_time = int(time.time())
        for user in users:
            last_seen_key = f"bot:user:{user}:last_seen"
            last_seen_str = bot_cache.get(last_seen_key)
            if last_seen_str:
                last_seen = int(last_seen_str)
                if current_time - last_seen > 600:  # 10 minutes
                    bot_cache.delete_by_prefix(f"bot:user:{user}:")

        print("✓ Cleaned up inactive users")
        print(f"✓ Final bot cache size: {bot_cache.size()}")

    simulate_bot_user_states()

    print_separator("Advanced Demo Complete")
    print("All advanced features demonstrated successfully!")
    print("\nSantaCache advanced capabilities include:")
    print("  • Batch operations for performance")
    print("  • Pattern-based operations for bot data management")
    print("  • Advanced TTL control")
    print("  • Statistics and monitoring")
    print("  • Utility functions for common bot patterns")
    print("  • Custom cleanup operations")
    print("  • Thread-safe concurrent access")


if __name__ == "__main__":
    main()
