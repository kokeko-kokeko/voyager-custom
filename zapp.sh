#!/bin/bash

# base principle
# .bin -> prev -> 1,2,3... backup
# .bin prev add git branch name for independent backup
#

echo -e "\e[;32m---- start! ----\e[m\a"
date --utc '+%Y-%m-%dT%H:%M:%S'

echo -e "\e[;32m---- search zsa zapp on Windows ----\e[m\a"
declare -r win_user=$(cmd.exe /q /c "echo %USERNAME%" 2>/dev/null | tr -d '\r')

# fixed search path
declare -r zapp="/mnt/c/Users/${win_user}/voyager/zapp.exe"

echo $zapp

$zapp --version || exit 1

if [ "$#" -eq 0 ]
then
    $zapp devices
else
    #echo "$#"
    $zapp "$@"
fi

echo -e "\e[;32m---- done! ----\e[m\a"
date --utc '+%Y-%m-%dT%H:%M:%S'