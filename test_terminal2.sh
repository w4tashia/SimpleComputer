echo -e "\033c"

echo -e "\033(0"

row=10
col=5

for ((i = 0; i < 8; i++)); do
    for ((j = 0; j < 8; j++)); do
        tput cup $((row + i)) $((col + j))
        if ((i == 0 && j == 0)); then echo -n "l"
        elif ((i == 0 && j == 7)); then echo -n "k"
        elif ((i == 7 && j == 0)); then echo -n "m"
        elif ((i == 7 && j == 7)); then echo -n "j"
        elif ((i == 0 || i == 7)); then echo -n "q"
        elif ((j == 0 || j == 7)); then echo -n "x" 
        else echo -n " " 
        fi
    done
done


digit=3

bigchar=(
  " aaaaa  "
  "a     a "
  "      a "
  "   aaa  "
  "      a "
  "a     a "
  " aaaaa  "
  "        "
)

for ((i = 0; i < 8; i++)); do
  tput cup $((row + i)) $((col + 1))
  line=${bigchar[$i]}
  for ((j = 0; j < ${#line}; j++)); do
    char="${line:$j:1}"
    if [[ "$char" == "a" ]]; then
      echo -n "a"
    else
      echo -n " "
    fi
  done
done

echo -e "\033(B"

tput cup $((row + 9)) 0
