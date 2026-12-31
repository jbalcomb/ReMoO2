#!/bin/bash
# narrow.sh START.GAM REF.GAM STEPSFILE [DRAFTS...] : grp.sh over 6 groups again and again until single drafts remain (SEED=n as for REF)
cd "$(dirname "$0")"; s=$1 r=$2 st=$3; shift 3; L=("$@"); [ $# = 0 ] && L=($(cat drafts.txt))
while :; do
  n=${#L[@]}; k=$((n<6?n:6)); G=(); for ((i=0;i<k;i++)); do g=; for ((j=i;j<n;j+=k)); do g+="${L[$j]} "; done; G+=("$g"); done
  ./grp.sh "$s" "$r" "$st" "${G[@]}" | tee narrow.out
  L=(); i=0; while read -r l; do [[ $l == grp* ]] || continue; [[ $l == *SAME* ]] || L+=(${G[$i]}); i=$((i+1)); done < narrow.out
  [ ${#L[@]} = 0 ] || [ $n -le 6 ] || [ ${#L[@]} = $n ] && break
done
echo "RESULT ${L[*]}"
