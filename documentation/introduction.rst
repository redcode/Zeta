============
Introduction
============

.. |stdint_h| replace:: ``<stdint.h>``
.. _stdint_h: https://en.cppreference.com/c/header/stdint

Zeta is a multi-platform, dependency-free, header-only library for C and C++ whose main purpose is to make writing portable code easier. It provides a unified abstraction layer over the differences between compilers, language standards, architectures, operating systems and data models. This saves programmers a large amount of preprocessor conditional code and makes projects easier to maintain.

Writing portable code often means dealing with a large amount of low-level variation: the compiler may be old or new, it may support only part of a language standard, the target may use a different data model, byte order or floating-point representation, and the available standard library headers depend on both the language dialect and the environment. Zeta's inspection system determines what the compiler and target platform actually provide and exposes it through a consistent interface. As a result, facilities that are not available in every language dialect or standard library, such as fixed-width integral types in `C89 <https://en.wikipedia.org/wiki/ANSI_C>`_, remain uniformly accessible.

What Zeta provides
==================

In addition to this abstraction layer, Zeta is a toolbox of general-purpose utilities:

* **Compiler and platform inspection.** The inspection system identifies the compiler and its version, the active language dialect, and the capabilities and features it supports. Related modules describe the target architecture, operating system, platform, data model, byte order, character set and floating-point formats. The information is exposed through macros and traits that can be used directly by programs or by other Zeta components.
* **Portable types.** Fixed-width signed and unsigned integer types, real types, pointer and size types, and their associated limits and constants, defined consistently across languages and platforms.
* **Macros.** Facilities for working with tokens, variadic arguments, bit fields, language features, structure packing, inline functions and other constructs that differ between compilers or dialects.
* **C++ traits and metaprogramming.** A broad set of type traits and transformations, compile-time constants, type lists and type-name and type-hash facilities, usable according to the features available in the C++ dialect.
* **Classes and utilities.** Reusable components such as two- and three-dimensional coordinates, pairs and tuples, functors, string views, spans, ranges, rectangles and other small abstractions that are useful in many kinds of programs.
* **Formats and protocols.** Descriptions and helpers for common representations, including character sets, floating-point formats, key maps, snapshot formats, storage medium images and communication protocols.

Design principles
=================

Header-only and modular
    Zeta has no compiled library to build or link. Every component is available as a separate header, so only the parts that a program needs are included.

Truthful inspection
    The compiler drivers expose what the compiler actually predefines or implements, instead of hardcoding assumptions about a platform. When a compiler does not provide a piece of information directly, the corresponding inspection module derives it from other available data.

Self-contained
    Zeta does not depend on an operating system or on external libraries. Components that need something beyond the freestanding language environment state it explicitly, allowing programs to use only the subset that fits their target.

Complementary to the standard library
    Zeta does not try to replace the C or C++ standard library or to force a programming style. It fills gaps, such as fixed-width types in old C dialects, and provides facilities that complement what the language already offers.

Wide compatibility
    The library works with compilers ranging from old C89 and C++98 toolchains to modern C and C++ implementations, adapting to the features actually available in each one.

Where Zeta can be used
======================

Zeta can be used in low-level code that avoids depending on the standard library, targets bare-metal systems or implements algorithms that reserve no memory and use no external APIs. It can also be used in high-level applications with user interfaces and large frameworks. The library does not impose an architecture, a runtime or a memory model: it provides definitions, abstractions and small utilities that compile away or stay out of the way until they are actually used. These uses are not mutually exclusive.

Zeta is released under the terms of the GNU Lesser General Public License, version 3 or later.
