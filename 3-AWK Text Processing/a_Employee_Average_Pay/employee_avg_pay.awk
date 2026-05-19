#!/usr/bin/awk -f
# AWK Script: Employee Average Pay
# Input file format (space separated): EmpID  Name  HoursWorked  HourlyRate
# Run: awk -f employee_avg_pay.awk employees.txt

BEGIN {
    print "======================================"
    print "       Employee Pay Report"
    print "======================================"
    printf "%-8s %-15s %-12s %-12s %-12s\n", "EmpID", "Name", "Hours", "Rate", "Gross Pay"
    print "--------------------------------------"
    total_pay = 0
    count = 0
}

NR > 1 {
    gross = $3 * $4
    total_pay += gross
    count++
    printf "%-8s %-15s %-12s %-12s %-12.2f\n", $1, $2, $3, $4, gross
}

END {
    print "--------------------------------------"
    if (count > 0)
        printf "Average Pay: %.2f\n", total_pay / count
    else
        print "No employee records found."
    print "======================================"
}
