#!/bin/bash

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    test_maps.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: blucken <blucken@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/26 14:30:00 by blucken           #+#    #+#              #
#    Updated: 2025/06/26 13:08:22 by blucken          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Configuration
PROGRAM="./cub3D"
MAPS_DIR="maps"
LOG_FILE="test_results.log"
GOOD_MAPS_DIR="$MAPS_DIR/good"
BAD_MAPS_DIR="$MAPS_DIR/bad"
TIMEOUT_DURATION=5
FORBIDDEN_FILE="$BAD_MAPS_DIR/forbidden.cub"
FORBIDDEN_PERMISSIONS=""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Statistics
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0
GOOD_MAPS_PASSED=0
GOOD_MAPS_FAILED=0
BAD_MAPS_PASSED=0
BAD_MAPS_FAILED=0

# Functions
print_header() {
    echo -e "${BLUE}=================================="
    echo -e "     CUB3D MAP TESTING SUITE"
    echo -e "==================================${NC}"
    echo ""
}

print_separator() {
    echo -e "${CYAN}----------------------------------${NC}"
}

log_message() {
    local message="$1"
    echo "$message" | tee -a "$LOG_FILE"
}

log_test_result() {
    local test_type="$1"
    local map_file="$2"
    local expected="$3"
    local result="$4"
    local exit_code="$5"
    local output="$6"
    
    local timestamp=$(date '+%Y-%m-%d %H:%M:%S')
    
    echo "[$timestamp] TEST: $test_type - $map_file" >> "$LOG_FILE"
    echo "Expected: $expected" >> "$LOG_FILE"
    echo "Result: $result" >> "$LOG_FILE"
    echo "Exit Code: $exit_code" >> "$LOG_FILE"
    echo "Output:" >> "$LOG_FILE"
    echo "$output" >> "$LOG_FILE"
    echo "----------------------------------------" >> "$LOG_FILE"
}

compile_program() {
    echo -e "${YELLOW}Compiling cub3D...${NC}"
    if make > compile.log 2>&1; then
        echo -e "${GREEN}✅ Compilation successful${NC}"
        log_message "Compilation: SUCCESS"
        return 0
    else
        echo -e "${RED}❌ Compilation failed${NC}"
        log_message "Compilation: FAILED"
        log_message "Compilation errors:"
        cat compile.log >> "$LOG_FILE"
        return 1
    fi
}

test_map() {
    local map_path="$1"
    local map_name=$(basename "$map_path")
    local expected_result="$2"  # "PASS" or "FAIL"
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    echo -e "${CYAN}Testing: $map_name${NC}"
    
    # Run the program with timeout and capture output
    local output
    local exit_code
    
    if command -v timeout > /dev/null 2>&1; then
        # Use timeout command if available (Linux/some macOS)
        output=$(timeout "$TIMEOUT_DURATION" "$PROGRAM" "$map_path" 2>&1)
        exit_code=$?
        if [ $exit_code -eq 124 ]; then
            output="$output\nTIMEOUT: Program exceeded $TIMEOUT_DURATION seconds"
        fi
    else
        # Fallback for systems without timeout command
        "$PROGRAM" "$map_path" > /tmp/cub3d_output_$$ 2>&1 &
        local pid=$!
        local count=0
        while [ $count -lt $TIMEOUT_DURATION ] && kill -0 "$pid" 2>/dev/null; do
            sleep 1
            count=$((count + 1))
        done
        
        if kill -0 "$pid" 2>/dev/null; then
            kill -TERM "$pid" 2>/dev/null
            sleep 1
            kill -KILL "$pid" 2>/dev/null
            output=$(cat /tmp/cub3d_output_$$ 2>/dev/null || echo "")
            output="$output\nTIMEOUT: Program exceeded $TIMEOUT_DURATION seconds"
            exit_code=124
        else
            wait "$pid"
            exit_code=$?
            output=$(cat /tmp/cub3d_output_$$ 2>/dev/null || echo "")
        fi
        # Clean up temporary file
        rm -f /tmp/cub3d_output_$$
    fi
    
    # Determine if test passed based on expected result and exit code
    local test_passed=false
    
    if [ "$expected_result" = "PASS" ]; then
        # Good maps should exit with code 0
        if [ $exit_code -eq 0 ]; then
            test_passed=true
        fi
    else
        # Bad maps should exit with non-zero code
        if [ $exit_code -ne 0 ] && [ $exit_code -ne 124 ]; then
            test_passed=true
        fi
    fi
    
    # Update statistics and display results
    if [ "$test_passed" = true ]; then
        echo -e "  ${GREEN}✅ PASS${NC}"
        PASSED_TESTS=$((PASSED_TESTS + 1))
        
        if [ "$expected_result" = "PASS" ]; then
            GOOD_MAPS_PASSED=$((GOOD_MAPS_PASSED + 1))
        else
            BAD_MAPS_PASSED=$((BAD_MAPS_PASSED + 1))
        fi
        
        log_test_result "$expected_result" "$map_name" "$expected_result" "PASS" "$exit_code" "$output"
    else
        echo -e "  ${RED}❌ FAIL${NC}"
        FAILED_TESTS=$((FAILED_TESTS + 1))
        
        if [ "$expected_result" = "PASS" ]; then
            GOOD_MAPS_FAILED=$((GOOD_MAPS_FAILED + 1))
        else
            BAD_MAPS_FAILED=$((BAD_MAPS_FAILED + 1))
        fi
        
        log_test_result "$expected_result" "$map_name" "$expected_result" "FAIL" "$exit_code" "$output"
        
        # Show error output for failed tests
        if [ ! -z "$output" ]; then
            echo -e "  ${YELLOW}Output:${NC}"
            echo "$output" | sed 's/^/    /'
        fi
    fi
    
    echo ""
}

test_good_maps() {
    echo -e "${GREEN}Testing GOOD maps (should PASS):${NC}"
    print_separator
    
    if [ ! -d "$GOOD_MAPS_DIR" ]; then
        echo -e "${RED}Error: Directory $GOOD_MAPS_DIR not found${NC}"
        return
    fi
    
    for map_file in "$GOOD_MAPS_DIR"/*.cub; do
        if [ -f "$map_file" ]; then
            test_map "$map_file" "PASS"
        fi
    done
}

test_bad_maps() {
    echo -e "${RED}Testing BAD maps (should FAIL):${NC}"
    print_separator
    
    if [ ! -d "$BAD_MAPS_DIR" ]; then
        echo -e "${RED}Error: Directory $BAD_MAPS_DIR not found${NC}"
        return
    fi
    
    for map_file in "$BAD_MAPS_DIR"/*; do
        if [ -f "$map_file" ]; then
            test_map "$map_file" "FAIL"
        fi
    done
}

print_statistics() {
    echo -e "${PURPLE}=================================="
    echo -e "           TEST RESULTS"
    echo -e "==================================${NC}"
    echo ""
    echo -e "${BLUE}Overall Statistics:${NC}"
    echo -e "  Total tests: $TOTAL_TESTS"
    echo -e "  ${GREEN}Passed: $PASSED_TESTS${NC}"
    echo -e "  ${RED}Failed: $FAILED_TESTS${NC}"
    
    if [ $TOTAL_TESTS -gt 0 ]; then
        local success_rate=$((PASSED_TESTS * 100 / TOTAL_TESTS))
        echo -e "  Success rate: ${success_rate}%"
    fi
    
    echo ""
    echo -e "${BLUE}Good Maps (should pass):${NC}"
    echo -e "  ${GREEN}Passed: $GOOD_MAPS_PASSED${NC}"
    echo -e "  ${RED}Failed: $GOOD_MAPS_FAILED${NC}"
    
    echo ""
    echo -e "${BLUE}Bad Maps (should fail):${NC}"
    echo -e "  ${GREEN}Correctly failed: $BAD_MAPS_PASSED${NC}"
    echo -e "  ${RED}Incorrectly passed: $BAD_MAPS_FAILED${NC}"
    
    echo ""
    echo -e "${CYAN}Log file: $LOG_FILE${NC}"
    
    # Log statistics
    log_message ""
    log_message "=== FINAL STATISTICS ==="
    log_message "Total tests: $TOTAL_TESTS"
    log_message "Passed: $PASSED_TESTS"
    log_message "Failed: $FAILED_TESTS"
    log_message "Good maps passed: $GOOD_MAPS_PASSED"
    log_message "Good maps failed: $GOOD_MAPS_FAILED"
    log_message "Bad maps correctly failed: $BAD_MAPS_PASSED"
    log_message "Bad maps incorrectly passed: $BAD_MAPS_FAILED"
    
    if [ $TOTAL_TESTS -gt 0 ]; then
        local success_rate=$((PASSED_TESTS * 100 / TOTAL_TESTS))
        log_message "Success rate: ${success_rate}%"
    fi
}

cleanup() {
    echo -e "${YELLOW}Cleaning up...${NC}"
    rm -f compile.log
    
    # Restore original permissions for forbidden.cub if they were saved
    if [ ! -z "$FORBIDDEN_PERMISSIONS" ] && [ -f "$FORBIDDEN_FILE" ]; then
        echo -e "${YELLOW}Restoring permissions for forbidden.cub...${NC}"
        chmod "$FORBIDDEN_PERMISSIONS" "$FORBIDDEN_FILE"
    fi
}

main() {
    # Initialize log file
    echo "CUB3D Map Testing Suite - $(date)" > "$LOG_FILE"
    echo "======================================" >> "$LOG_FILE"
    echo "" >> "$LOG_FILE"
    
    print_header
    
    # Check if we're in the right directory
    if [ ! -f "Makefile" ] || [ ! -d "$MAPS_DIR" ]; then
        echo -e "${RED}Error: Please run this script from the cub3D project root directory${NC}"
        echo -e "${RED}Make sure you have a Makefile and a $MAPS_DIR directory${NC}"
        exit 1
    fi
    
    # Setup permissions for forbidden.cub
    if [ -f "$FORBIDDEN_FILE" ]; then
        echo -e "${YELLOW}Setting up forbidden.cub permissions...${NC}"
        # Save current permissions
        FORBIDDEN_PERMISSIONS=$(stat -f "%Mp%Lp" "$FORBIDDEN_FILE" 2>/dev/null || stat -c "%a" "$FORBIDDEN_FILE" 2>/dev/null)
        # Set no permissions
        chmod 000 "$FORBIDDEN_FILE"
        echo -e "${GREEN}✅ forbidden.cub permissions set to 000${NC}"
    fi
    
    # Compile the program
    if ! compile_program; then
        echo -e "${RED}Cannot proceed without successful compilation${NC}"
        cleanup
        exit 1
    fi
    
    # Check if executable exists
    if [ ! -x "$PROGRAM" ]; then
        echo -e "${RED}Error: $PROGRAM not found or not executable${NC}"
        cleanup
        exit 1
    fi
    
    echo ""
    echo -e "${YELLOW}Starting map tests...${NC}"
    echo ""
    
    # Test good maps
    test_good_maps
    
    # Test bad maps
    test_bad_maps
    
    # Print final statistics
    print_statistics
    
    # Cleanup
    cleanup
    
    echo -e "${BLUE}Testing complete!${NC}"
    
    # Exit with appropriate code
    if [ $FAILED_TESTS -eq 0 ]; then
        exit 0
    else
        exit 1
    fi
}

# Handle interruption
trap 'echo -e "\n${YELLOW}Test interrupted by user${NC}"; cleanup; exit 130' INT TERM

# Run main function
main "$@"
