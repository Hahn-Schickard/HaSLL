#!/bin/bash 

IGNORES_ARRAY=()

check_lcov(){
    lcov --version
    if [ $? -ne 0 ];
    then
        echo "lcov not found! Please install lcov on your system to use this script!"
        exit 1
    fi
}

cleanup_workplace(){
    if [ -f ./code_coverage.info ]
    then
        rm ./code_coverage.info 
    fi 

    if [ -d code_coverage_report ]
    then 
        rm -rf code_coverage_report
    fi
}

read_file_into_array(){
    SCRIPT_PATH="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
    if [ -f ${SCRIPT_PATH}/Coverage_Ignores.txt ];
    then
        while IFS= read -r line; do
            IGNORES_ARRAY+=("$line")
        done < ${SCRIPT_PATH}/Coverage_Ignores.txt
    else
        echo "No ignores file found for coverage report generation! Please create atleast an empty file named Coverage_Ignores.txt"
        exit 1
    fi
}

collect_coverage_data(){
    lcov --directory build/ --capture --output-file ./code_coverage.info -rc lcov_branch_coverage=1 
}

remove_ignored_dirs(){
    echo "Ignore patterns: ${IGNORES_ARRAY[@]}"
    for ignore_pattern in "${IGNORES_ARRAY[@]}"
    do 
        echo "Ignoring files under: ${ignore_pattern} pattern"
        lcov --remove code_coverage.info "${ignore_pattern}" -o code_coverage.info
    done
}

list_trace_info(){
    lcov --list code_coverage.info
    if [ $? -ne 0 ];
    then
        echo "Tracefile is empty, aborting!"
        exit 1
    fi
}

generate_html(){
    genhtml code_coverage.info --branch-coverage --output-directory ./code_coverage_report/
}

check_lcov
cleanup_workplace
read_file_into_array
collect_coverage_data
remove_ignored_dirs
list_trace_info
generate_html