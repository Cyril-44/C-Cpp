set -e
B=10
for ((i=1;;i++)) do
  if ((i%B==1)); then
    echo Testing round $i....
  fi
  ./card.gen > card.in
  ./card.bf < card.in > card.ans
  ./card < card.in > card.out
  diff -Z card.out card.ans
done

