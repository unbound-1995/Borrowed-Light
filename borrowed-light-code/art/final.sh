cd /home/claude/game/art; mkdir -p rf
for i in 0 1 2 3 4 5 6 7 8 9; do ./rooms2 still:$i 3 rf; done
for r in STREET SQUARE HOME YARD ORSO STAIR LAMPTOP CHUTE1 CHUTE2 CAMP TAMSIN HOLLOW SOREN TUNNEL GARDEN TERRACE DOWN1 DOWN2 DOWN3 DUEL THRONE; do ./rooms2 $r 2 rf; done; echo ok > rf/ok
