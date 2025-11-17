cmake_minimum_required(VERSION 3.16)
project(espeak-ng-example)

set(EXTRA_COMPONENT_DIRS components/arduino-audio-tools components/arduino-posix-fs components/arduino-espeak-ng)

idf_component_register(SRCS "esp_picotts.c" "esp_picorsrc.c"
                    INCLUDE_DIRS "include" "components/arduino-espeak-ng/src"
                    REQUIRES arduino-espeak-ng)
