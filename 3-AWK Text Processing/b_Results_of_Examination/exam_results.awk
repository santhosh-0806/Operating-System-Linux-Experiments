#!/usr/bin/awk -f
# AWK Script: Results of Examination
# Input format: RollNo  Name  Sub1  Sub2  Sub3  Sub4  Sub5
# Run: awk -f exam_results.awk students.txt

BEGIN {
    pass_mark = 40
    print "=================================================================="
    print "                    EXAMINATION RESULT SHEET"
    print "=================================================================="
    printf "%-8s %-15s %-8s %-8s %-8s %-8s %-8s %-8s %s\n", \
           "Roll", "Name", "S1", "S2", "S3", "S4", "S5", "Total", "Result"
    print "------------------------------------------------------------------"
    total_students = 0
    passed = 0
}

NR > 1 {
    total = $3 + $4 + $5 + $6 + $7
    avg = total / 5
    result = "PASS"

    for (i = 3; i <= 7; i++) {
        if ($i < pass_mark) {
            result = "FAIL"
            break
        }
    }

    if (result == "PASS") passed++
    total_students++

    printf "%-8s %-15s %-8s %-8s %-8s %-8s %-8s %-8s %s\n", \
           $1, $2, $3, $4, $5, $6, $7, total, result
}

END {
    print "=================================================================="
    printf "Total Students: %d  |  Passed: %d  |  Failed: %d\n", \
           total_students, passed, (total_students - passed)
    print "=================================================================="
}
