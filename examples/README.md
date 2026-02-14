# SantaCache Examples

Примеры использования SantaCache.

## Установка

```bash
pip install git+https://github.com/sentra-chm/SantaCache.git
```

## Доступные примеры

### 1. Базовое использование (`example_usage.py`)

Основные операции:

- set/get с TTL
- Удаление и очистка
- Тест производительности

**Запуск:**

```bash
python examples/example_usage.py
```

### 2. Расширенные функции (`advanced_example.py`)

Продвинутые возможности:

- TTL управление
- Batch операции
- Pattern операции
- Статистика
- Bot сценарии

**Запуск:**

```bash
python examples/advanced_example.py
```

## Ключевые паттерны

### Именование ключей

```python
"bot:user:{user_id}:state"
"bot:rate_limit:{user_id}:{command}"
"bot:session:{session_id}:data"
```

### TTL значения

- User states: 5-15 минут
- Rate limits: согласно лимитам
- Cached data: 5-30 минут
- Sessions: 30 минут - несколько часов

### Оптимизация

- Используйте batch операции
- Реализуйте периодическую очистку
- Следите за hit rate

## Устранение проблем

1. **Import Error** - проверьте установку
2. **Build Errors** - нужен C++17 компилятор
3. **Memory Issues** - мониторьте размер кеша
4. **Performance** - используйте правильные TTL

## Документация

- [Основной README](../README.md)
- [API документация](../docs/API.md)
- [Руководство для ботов](../docs/BOT_GUIDE.md)
- [Оптимизация](../docs/PERFORMANCE.md)
