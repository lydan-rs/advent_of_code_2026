#!/usr/bin/env bash

if [ -z "$1" ]
  then
    echo "No argument supplied"
fi

sed 's/[-,]/\t/g' $1 | awk -F'\t' '
BEGIN{OFS="\t"}
{
	if (NF < 5) {
		for (i=NF+1; i<=5; i++) {
			$i = -1
		}
	}
	print
}'
