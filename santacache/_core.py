try:
    from . import _santacache
except ImportError as e:
    raise ImportError(
        "Failed to import SantaCache compiled module. "
        "Please make sure the package is properly built with: "
        "pip install ."
    ) from e


SantaCache = _santacache.SantaCache
CacheStats = _santacache.CacheStats
CacheEntryInfo = _santacache.CacheEntryInfo

__all__ = ["SantaCache", "CacheStats", "CacheEntryInfo"]
