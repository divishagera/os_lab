#!/bin/bash
echo "Enter a Number"
read n
fact=1
i=$n
while [ $i -ge 1 ]
do
    fact=`expr $fact \* $i`
    i=`expr $i - 1`
done
echo "The Factorial of the given Number is $fact"
