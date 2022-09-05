# Introduction

%HaSLL - Hahn-Schickard Logging Library for Cpp (pronounced [hæs.əl](http://ipa-reader.xyz/?text=h%CA%8Cskl)) is a logger front-end with some filesystem management utilities. 

This project provides a generic logging interface with a default [SPD-Log](https://github.com/gabime/spdlog) based logger for users to use with an option to use custom logging mechanism implementations. For this reason, this project is split into two namespaces - HaSLI (Hahn-Schickard Logging Interface), which contains all of the interfaces that are used to interact with the library, and HaSLL (Hahn-Schickard Logging Library), which contains the base implementation of the interfaces. 

For the same reason, this documentation is split into two parts - [Using the library](1_user_docu.md) and [Adding new logging mechanisms](2_developer_docu.md) as well as the API documentation.