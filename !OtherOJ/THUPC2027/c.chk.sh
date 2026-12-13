set -e

for ((i=1;;i++)) do
  echo Testround $i...
  ./c.gen > c.in
  ./c < c.in > c.out
  ./c.bf < c.in > c.ans
  diff -Z c.out c.ans > /dev/null 2>&1
done