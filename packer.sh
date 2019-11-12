#!/bin/bash 

cpack --verbose 
echo $?
cat _CPack_Packages/Linux/TGZ/PreinstallOutput.log