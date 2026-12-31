# One line per source line from an engine brief: "Lnnn : asm | asm ..." (labels kept, bytes dropped, "dword ptr"
# removed, "word ptr" -> w, "byte ptr" -> b). Cuts a brief to a third.  awk -f tools/compact.awk brief.txt > compact.txt
/^CODE/ {on=1; next}
/^DATA/ {on=0}
on {l=substr($0,1,6); a=substr($0,43); gsub(/dword ptr /,"",a); gsub(/word ptr /,"w",a); gsub(/byte ptr /,"b",a); gsub(/ +/," ",a); sub(/^ +/,"",l); if (l!="") printf "\n%s: %s", l, a; else printf " | %s", a}
END {print ""}
