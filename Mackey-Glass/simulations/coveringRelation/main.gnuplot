set term wxt 0 size 800,600
set title 'Relacja Nakrywająca'
set xlabel 'n'
set ylabel 's'
set pointsize 1.5
set grid

safeReplot = ' \
    undefine STATS_*; \
    stats ARG1 nooutput; \
    if (exists("STATS_records")) { \
        replot \
    } \
    else { \
        clear \
    } \
'

plot \
    ARG1 index 0 with lines lw 2 lc rgb 'orange' title 'X', \
    ARG1 index 1 with lines lw 2 lc rgb 'cyan' title 'f(X)'

bind 'Close' 'exit'
bind 'End' 'exit'

while (1) {
    pause 1

    @safeReplot
}
