# SantaCache

Высокопроизводительный thread-safe TTL кеш на C++ с Python биндингами.

## Особенности

- **O(1) операции** - средняя сложность всех базовых операций
- **Thread-safe** - безопасен для использования в многопоточных приложениях
- **TTL поддержка** - автоматическое удаление устаревших записей
- **Bot-friendly** - pattern-based операции для управления данными ботов
- **Статистика** - встроенный мониторинг производительности

## Установка

```bash
pip install git+https://github.com/sentra-chm/SantaCache.git
```

## Быстрый старт

```python
import santacache
import time

cache = santacache.SantaCache()

# Базовое использование
cache.set("user:1", "Alice", 5)  # 5 секунд TTL
print(cache.get("user:1"))  # "Alice"

time.sleep(6)
print(cache.get("user:1"))  # None (истекло)
```

## Основные методы

### Базовые операции

```python
cache.set(key, value, ttl_seconds)      # Сохранить с TTL
value = cache.get(key)                   # Получить (None если нет)
cache.delete_key(key)                   # Удалить ключ
cache.clear()                           # Очистить всё
cache.size()                            # Размер кеша
cache.exists(key)                       # Проверить наличие
```

### TTL операции

```python
cache.get_ttl_remaining(key)            # Оставшееся время TTL
cache.extend_ttl(key, seconds)          # Продлить TTL
cache.set_ttl(key, seconds)             # Установить новый TTL
```

### Batch операции

```python
cache.set_multiple([(k1, v1), (k2, v2)], ttl_seconds)
values = cache.get_multiple([k1, k2, k3])
cache.delete_multiple([k1, k2])
```

### Pattern операции (для ботов)

```python
keys = cache.get_keys_by_prefix("bot:user:")
cache.delete_by_suffix(":expired")
```

### Utility функции

```python
value = cache.get_or_set(key, default, ttl_seconds)
cache.increment_counter(key, ttl_seconds)
cache.set_if_not_exists(key, value, ttl_seconds)
```

### Статистика

```python
stats = cache.get_stats()
print(f"Hit rate: {stats.hit_rate:.2%}")
print(f"Entries: {stats.total_entries}")
```

## Bot примеры

```python
# Управление состояниями пользователей
cache.set(f"bot:user:{user_id}:state", "active", ttl_seconds=300)

# Rate limiting
if not cache.increment_counter(f"bot:limit:{user_id}", ttl_seconds=60):
    return "Too many requests"

# Кеширование результатов API
result = cache.get_or_set("api:weather:london", get_weather, ttl_seconds=300)
```

## Производительность

- **Lookup**: O(1) средний случай
- **Insert**: O(1) средний случай  
- **Delete**: O(1) средний случай
- **Memory**: ~48 байт на запись + данные

## Требования

- C++17 совместимый компилятор
- Python 3.6+
- pybind11

## Документация

- [API документация](docs/API.md)
- [Руководство для ботов](docs/BOT_GUIDE.md)
- [Оптимизация производительности](docs/PERFORMANCE.md)

## Лицензия

Mozilla Public License 2.0
