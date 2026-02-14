# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

import os

import pybind11
from setuptools import Extension, setup
from setuptools.command.build_ext import build_ext


class Pybind11Extension(build_ext):
    def build_extensions(self):
        for ext in self.extensions:
            ext.include_dirs.append(pybind11.get_include())
            ext.include_dirs.append(pybind11.get_cmake_dir())
        super().build_extensions()


ext_modules = [
    Extension(
        "santacache._santacache",
        sources=[
            "binding.cpp",
            "temp_cache.cpp",
        ],
        define_macros=[("VERSION_INFO", '"dev"')],
        extra_compile_args=["-std=c++17"],
        include_dirs=[pybind11.get_include()],
    ),
]

setup(
    name="santacache",
    version="0.1.0",
    author="SantaCache",
    description="A thread-safe TTL cache implementation",
    long_description=open("README.md").read() if os.path.exists("README.md") else "",
    long_description_content_type="text/markdown",
    ext_modules=ext_modules,
    cmdclass={"build_ext": Pybind11Extension},
    zip_safe=False,
    python_requires=">=3.8",
    install_requires=["pybind11>=2.6.0"],
    packages=["santacache"],
    classifiers=[
        "Development Status :: 4 - Beta",
        "Intended Audience :: Developers",
        "Programming Language :: Python :: 3",
        "Programming Language :: Python :: 3.8",
        "Programming Language :: Python :: 3.9",
        "Programming Language :: Python :: 3.10",
        "Programming Language :: Python :: 3.11",
        "Programming Language :: Python :: 3.12",
        "Programming Language :: C++",
        "Topic :: Software Development :: Libraries :: Python Modules",
        "Topic :: Database :: Front-Ends",
        "Topic :: System :: Caching",
    ],
)
