a=1.303
b=739.3244232
c=$(printf "$a + $b" | bc -l)
d="$a"+"$b"
printf "$c\n"
printf "$d"