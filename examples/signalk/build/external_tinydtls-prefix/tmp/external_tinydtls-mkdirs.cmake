# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/pi/wakaamaNode/src/wakaama/transport/tinydtls/third_party/tinydtls"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src/external_tinydtls-build"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/tmp"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src/external_tinydtls-stamp"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src"
  "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src/external_tinydtls-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src/external_tinydtls-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/pi/wakaamaNode/examples/signalk/build/external_tinydtls-prefix/src/external_tinydtls-stamp${cfgdir}") # cfgdir has leading slash
endif()
