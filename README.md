# Zeta

[![](https://github.com/redcode/Zeta/actions/workflows/test-library.yml/badge.svg)](https://github.com/redcode/Zeta/actions/workflows/test-library.yml)
[![](https://github.com/redcode/Zeta/actions/workflows/build-documentation.yml/badge.svg)](https://github.com/redcode/Zeta/actions/workflows/build-documentation.yml)

## Introduction

[Zeta](https://zxe.io/software/Zeta) is a [header-only](https://en.wikipedia.org/wiki/Header-only), multi-platform, dependency-free library written in C and C++ whose main purpose is to make writing portable code easier. It provides a unified abstraction over the differences between compilers, language standards, architectures, operating systems and [data models](https://www.usenix.org/legacy/publications/login/standards/10.data.html). This saves programmers a large amount of preprocessor conditional code and makes projects easier to maintain.

Zeta's inspection system determines what the compiler and target platform actually provide and exposes it through a consistent interface. This makes features that may not be available in every language dialect or environment, such as fixed-width integral types in C89, uniformly accessible. Zeta does not depend on an operating system or on any external library, so it can be used both in [bare-metal](https://en.wikipedia.org/wiki/Bare_machine), freestanding or resource-constrained environments and in high-level applications built on top of large frameworks.

In addition to this abstraction layer, Zeta is a toolbox of general-purpose utilities: macros for working with tokens and language features, C++ traits and metaprogramming facilities, reusable classes such as coordinates, functors, tuples and string views, and descriptions of common data formats and protocols. Every component lives in its own header and can be included only when needed. Zeta supports C89 and C++98 toolchains as well as modern implementations, and is intended neither to impose a framework nor to replace the [standard library](https://en.wikipedia.org/wiki/Standard_library).

## Installation

The Zeta library is available through various package managers. For an up-to-date list and installation instructions, see the "[Installation](https://github.com/redcode/Zeta/wiki/Installation)" page on the repository wiki.

## Installation from source code

### Prerequisites

You will need [CMake](https://cmake.org) v3.12 or later to install the package and, optionally, a recent version of [Sphinx](https://www.sphinx-doc.org) to compile the documentation. Also, make sure that you have [LaTeX](https://www.latex-project.org) with PDF support installed on your system if you want to generate the documentation in PDF format.

### Configure

Once the prerequisites are met, create a directory and run `cmake` from there to prepare the build system:

```shell
mkdir build
cd build
cmake [options] <Zeta-project-directory>
```

The resulting build files can be configured by passing options to `cmake`. To show a complete list of those available along with their current settings, type the following:

```shell
cmake -LAH -N -B .
```

If in doubt, read the [CMake documentation](https://cmake.org/documentation/) for more information on configuration options. The following standard options of CMake are relevant:

* <span id="cmake_option_cmake_build_type">**<code>-D[CMAKE_BUILD_TYPE](https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html)=(Debug|Release|RelWithDebInfo|MinSizeRel)</code>**</span>  
	Choose the type of build (configuration) to generate.  
	The default is `Release`.

* <span id="cmake_option_cmake_install_prefix">**<code>-D[CMAKE_INSTALL_PREFIX](https://cmake.org/cmake/help/latest/variable/CMAKE_INSTALL_PREFIX.html)="\<path\>"</code>**</span>  
	Specify the installation prefix.  
	The default is `"/usr/local"` (on [UNIX](https://en.wikipedia.org/wiki/Unix) and [UNIX-like](https://en.wikipedia.org/wiki/Unix-like) operating systems).

<span id="cmake_package_options">Package-specific options</span> are prefixed with `Zeta_` and are as follows:

* <span id="cmake_option_zeta_install_cmakedir">**`-DZeta_INSTALL_CMAKEDIR="<path>"`**</span>  
	Specify the directory in which to install the CMake [config-file package](https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#config-file-packages).  
	The default is <code>"${[CMAKE_INSTALL_DATAROOTDIR](https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html)}/Zeta/cmake"</code>.

* <span id="cmake_option_zeta_install_pkgconfigdir">**`-DZeta_INSTALL_PKGCONFIGDIR="<path>"`**</span>  
	Specify the directory in which to install the [pkg-config](https://www.freedesktop.org/wiki/Software/pkg-config) [file](https://people.freedesktop.org/~dbn/pkg-config-guide.html).  
	The default is <code>"${[CMAKE_INSTALL_DATAROOTDIR](https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html)}/pkgconfig"</code>.

* <span id="cmake_option_zeta_sphinx_html_theme">**`-DZeta_SPHINX_HTML_THEME="[<name>]"`**</span>  
	Specify the Sphinx theme for the documentation in HTML format.  
	The default is `""` (use the default theme).

* <span id="cmake_option_zeta_with_cmake_support">**`-DZeta_WITH_CMAKE_SUPPORT=(YES|NO)`**</span>  
	Generate and install the CMake [config-file package](https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#config-file-packages).  
	The default is `NO`.

* <span id="cmake_option_zeta_with_html_documentation">**`-DZeta_WITH_HTML_DOCUMENTATION=(YES|NO)`**</span>  
	Build and install the documentation in HTML format.  
	It requires Sphinx.  
	The default is `NO`.

* <span id="cmake_option_zeta_with_pdf_documentation">**`-DZeta_WITH_PDF_DOCUMENTATION=(YES|NO)`**</span>  
	Build and install the documentation in PDF format.  
	It requires Sphinx and LaTeX with PDF support.  
	The default is `NO`.

* <span id="cmake_option_zeta_with_pkgconfig_support">**`-DZeta_WITH_PKGCONFIG_SUPPORT=(YES|NO)`**</span>  
	Generate and install the [pkg-config](https://www.freedesktop.org/wiki/Software/pkg-config) [file](https://people.freedesktop.org/~dbn/pkg-config-guide.html).  
	The default is `NO`.

* <span id="cmake_option_zeta_with_standard_documents">**`-DZeta_WITH_STANDARD_DOCUMENTS=(YES|NO)`**</span>  
	Install the standard text documents distributed with the package: [`AUTHORS`](AUTHORS), [`COPYING`](COPYING), [`COPYING.LESSER`](COPYING.LESSER), [`HISTORY`](HISTORY), [`README`](README) and [`THANKS`](THANKS).  
	The default is `NO`.

* <span id="cmake_option_zeta_with_tests">**`-DZeta_WITH_TESTS=(YES|NO)`**</span>  
	Build the test suite.  
	The default is `NO`.

### Build and install

Finally, once the build system is configured according to your needs, build and install the package:

```shell
cmake --build . [--config (Debug|Release|RelWithDebInfo|MinSizeRel)]
cmake --install . [--config <configuration>]
```

The [`--config`](https://cmake.org/cmake/help/latest/manual/cmake.1.html#cmdoption-cmake-build-config) option is only necessary for those [CMake generators](https://cmake.org/cmake/help/latest/manual/cmake-generators.7.html) that ignore [`CMAKE_BUILD_TYPE`](#cmake_option_cmake_build_type) (e.g., Xcode and Visual Studio).

### TL;DR

Use the following to install the library along with the development files into `$HOME/.local`:

```shell
mkdir work && cd work
git clone https://github.com/redcode/Zeta.git
cd Zeta
mkdir build && cd build
cmake \
	-DCMAKE_BUILD_TYPE=Release \
	-DCMAKE_INSTALL_PREFIX="$HOME/.local" \
	-DZeta_WITH_CMAKE_SUPPORT=YES \
	-DZeta_WITH_PKGCONFIG_SUPPORT=YES \
	..
cmake --install . --config Release
```

<sup>**[<sub><img src="https://zxe.io/software/Zeta/assets/images/sh.svg" height="14" width="19"></sub> install-Zeta.sh](https://zxe.io/software/Zeta/scripts/install-Zeta.sh)**</sup>

## Integration

### As an external dependency in CMake-based projects

Zeta [includes](#cmake_option_zeta_with_cmake_support) a [config-file package](https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#config-file-packages) for integration into CMake-based projects, as well as a [find-module](https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#find-module-packages) (<code>CMake/[FindZeta.cmake](CMake/FindZeta.cmake)</code> inside its source code tree) that you can copy to a directory in your [`CMAKE_MODULE_PATH`](https://cmake.org/cmake/help/latest/variable/CMAKE_MODULE_PATH.html). CMake searches for find-modules before config-file packages, so the find-module takes precedence, even if the config-file package is installed. To prefer the config-file package, set [`CMAKE_FIND_PACKAGE_PREFER_CONFIG`](https://cmake.org/cmake/help/latest/variable/CMAKE_FIND_PACKAGE_PREFER_CONFIG.html) to `YES`. Use [`find_package`](https://cmake.org/cmake/help/latest/command/find_package.html) to find the `Zeta` package. This creates the `Zeta` imported [interface library](https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html#interface-libraries) target.

Example:

```cmake
find_package(Zeta REQUIRED)
target_link_libraries(your-target Zeta)
```

### As a CMake subproject

To embed the Zeta library as a CMake subproject, extract its [source code tarball](https://zxe.io/software/Zeta/download) (or clone its repository) into a subdirectory of another project. Then use [`add_subdirectory`](https://cmake.org/cmake/help/latest/command/add_subdirectory.html) in the parent project to add the Zeta source code tree to the build process.

Example:

```cmake
add_subdirectory(dependencies/Zeta)
target_link_libraries(your-target Zeta)
```

### Non-CMake-based projects

Since Zeta is header-only, there is no library to build or link. Just copy or install it wherever you prefer and add the directory containing the `Z/` headers (`API` inside the Zeta source code tree) to your project's include path.

## License

Copyright © 2006-2026 Manuel Sainz de Baranda y Goñi.

<img src="https://zxe.io/software/Zeta/assets/images/lgplv3.svg" height="70" width="160" align="right">

This library is [free software](https://www.gnu.org/philosophy/free-sw.html): you can redistribute it and/or modify it under the terms of the [GNU Lesser General Public License](https://www.gnu.org/licenses/lgpl-3.0.html) as published by the [Free Software Foundation](https://www.fsf.org), either version 3 of the License, or (at your option) any later version.

**This library is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE**. See the GNU Lesser General Public License for more details.

You should have received a [copy](COPYING.LESSER) of the GNU Lesser General Public License along with this library. If not, see <https://www.gnu.org/licenses/>.
