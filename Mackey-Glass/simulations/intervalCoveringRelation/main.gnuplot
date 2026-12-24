set term wxt 0 size 800,600
set title 'Przedziałowa Relacja Nakrywająca'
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
    ARG1 index 1 with lines lw 2 lc rgb 'cyan' title 'X L', \
    ARG1 index 2 with lines lw 2 lc rgb 'red' title 'X R', \
    ARG1 index 3 with lines lw 2 lc rgb 'green' title 'f(X)', \
    ARG1 index 4 with lines lw 2 lc rgb 'blue' title 'f(X) L', \
    ARG1 index 5 with lines lw 2 lc rgb 'yellow' title 'f(X) R'

bind 'Close' 'exit'
bind 'End' 'exit'

while (1) {
    pause 1

    @safeReplot
}
