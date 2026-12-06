for ((i=1; ;i++)) do
  echo Test round $i...
  ./P10081.gen > P10081.in
  ./P10081 < P10081.in > P10081.out
  ./P10081.bf < P10081.in > P10081.ans
  if ! diff -q P10081.out P10081.ans; then
    echo Wrong Answer on test $i
    exit 1
  fi
done