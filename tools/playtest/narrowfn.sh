#!/bin/bash
# narrowfn.sh START.GAM REF.GAM STEPSFILE TRIAL.c [FUNC...] : like narrow.sh, over the routines of one draft (SEED=n as for REF)
cd "$(dirname "$0")"; s=$1 r=$2 st=$3 t=$4; shift 4; L=("$@")
[ $# = 0 ] && L=($(python3 - $t <<'P'
import re,sys
s=open('../../trials/'+sys.argv[1],encoding='latin-1',newline='').read().replace('\r\n','\n')
print(*dict.fromkeys(re.findall(r'^[A-Za-z_][^\n;=]*?\b(\w+)\([^;{}]*\)\s*\n\{\n',s,re.M)))
P
)); echo "${#L[@]} routines"
while :; do
  n=${#L[@]}; k=$((n<6?n:6)); G=(); for ((i=0;i<k;i++)); do g=; for ((j=i;j<n;j+=k)); do g+="${L[$j]},"; done; G+=("$t:${g%,}"); done
  ./grp.sh "$s" "$r" "$st" "${G[@]}" | tee narrowfn.out
  L=(); i=0; while read -r l; do [[ $l == grp* ]] || continue; [[ $l == *SAME* ]] || L+=($(tr , ' ' <<< "${G[$i]#*:}")); i=$((i+1)); done < narrowfn.out
  [ ${#L[@]} = 0 ] || [ $n -le 6 ] || [ ${#L[@]} = $n ] && break
done
echo "RESULT ${L[*]}"
