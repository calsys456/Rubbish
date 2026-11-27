countp=0
countf=0

for (( i=0; i<300; i++ )); do
    fstnum=$(printf '%d.%d' "$((RANDOM))" "$((RANDOM))")
    opc=6
    print="$fstnum"
    while ((opc != 0)); do
        opc=$((RANDOM % 5))
        a=$(printf '%d.%d' "$((RANDOM))" "$((RANDOM))")
        if ((${#print} + 1 + ${#a} > 255)); then
            break
        fi
        if ((opc == 1)); then
            print="$print"+"$a"
        elif ((opc == 2)); 
            print="$print"-"$a"
        elif ((opc == 3)); then
            print="$print"*"$a"
        elif ((opc == 4)); then
            if [[ $(printf '%s == 0\n' "$a" | bc -l) == 1 ]]; then
                continue
            else
                print="$print"/"$a"
            fi
        fi
    done
    result=$(printf '%.6f' "$(printf '%s\n' "$print" | bc -l)")
    resultc=$(printf '%s\n' "$print" | ./very_trashy_calculator)
    if [[ "$result" == "$resultc" ]]; then
        printf '%s | %f | %f | %s\n' "$print" "$result" "$resultc" 'PASS' >> test_result.txt
        ((countp++))
    else
        printf '%s | %f | %f | %s\n' "$print" "$result" "$resultc" 'FAIL' >> test_result.txt
        ((countf++))
    fi
done
printf 'PASS: %d, FAIL: %d\n' "$countp" "$countf" >> test_result.txt

alias bcc="bc $@ | printf '%.2f'"