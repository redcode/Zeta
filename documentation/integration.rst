===========
Integration
===========

.. |CMAKE_FIND_PACKAGE_PREFER_CONFIG| replace:: ``CMAKE_FIND_PACKAGE_PREFER_CONFIG``
.. _CMAKE_FIND_PACKAGE_PREFER_CONFIG: https://cmake.org/cmake/help/latest/variable/CMAKE_FIND_PACKAGE_PREFER_CONFIG.html

.. |CMAKE_MODULE_PATH| replace:: ``CMAKE_MODULE_PATH``
.. _CMAKE_MODULE_PATH: https://cmake.org/cmake/help/latest/variable/CMAKE_MODULE_PATH.html

.. |find_package| replace:: ``find_package``
.. _find_package: https://cmake.org/cmake/help/latest/command/find_package.html

.. |add_subdirectory| replace:: ``add_subdirectory``
.. _add_subdirectory: https://cmake.org/cmake/help/latest/command/add_subdirectory.html

As an external dependency in CMake-based projects
=================================================

Zeta includes a `config-file package <https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#config-file-packages>`_ for integration into CMake-based projects, as well as a `find-module <https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html#find-module-packages>`_ (``CMake/FindZeta.cmake`` inside its source code tree) that you can copy to a directory in your |CMAKE_MODULE_PATH|_. CMake searches for find-modules before config-file packages, so the find-module takes precedence, even if the config-file package is installed. To prefer the config-file package, set |CMAKE_FIND_PACKAGE_PREFER_CONFIG|_ to ``YES``. Use |find_package|_ to find the ``Zeta`` package. This creates the ``Zeta`` imported `interface library <https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html#interface-libraries>`_ target.

Example:

.. code-block:: cmake

   find_package(Zeta REQUIRED)
   target_link_libraries(your-target Zeta)

As a CMake subproject
=====================

To embed the Zeta library as a CMake subproject, extract its `source code tarball <https://zxe.io/software/Zeta/download>`_ (or clone its repository) into a subdirectory of another project. Then use |add_subdirectory|_ in the parent project to add the Zeta source code tree to the build process.

Example:

.. code-block:: cmake

   add_subdirectory(dependencies/Zeta)
   target_link_libraries(your-target Zeta)

Non-CMake-based projects
========================

Since Zeta is header-only, there is no library to build or link. Just copy or install it wherever you prefer and add the directory containing the ``Z/`` headers (``API`` inside the Zeta source code tree) to your project's include path.
