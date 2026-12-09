set -e
B=100
for ((i=1;;i++)) do
  if ((i%B==1)); then
    echo Test round $i...
  fi
  ./bamboo.gen > bamboo.in
  ./bamboo.bf < bamboo.in > bamboo.ans
  ./bamboo < bamboo.in > bamboo.out
  diff -Z bamboo.out bamboo.ans
done