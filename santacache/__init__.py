# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

try:
    from ._santacache import SantaCache, CacheStats, CacheEntryInfo
except ImportError:
    try:
        from santacache import SantaCache, CacheStats, CacheEntryInfo
    except ImportError as e:
        raise ImportError(
            "Failed to import SantaCache compiled module. "
            "Please make sure the package is properly built with: "
            "pip install ."
        ) from e

__version__ = "0.1.0"
__all__ = ["SantaCache", "CacheStats", "CacheEntryInfo"]
