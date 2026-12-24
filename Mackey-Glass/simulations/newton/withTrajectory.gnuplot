set term wxt 0 size 800,600
set title 'Sekcja Poincare'
set xlabel 'x'
set ylabel 'y'
set grid

safeReplot = ' \
    undefine ONE_*; \
    undefine TWO_*; \
    stats ARG1 name "ONE" nooutput; \
    stats ARG2 name "TWO" nooutput; \
    if (exists("ONE_records") && exists("TWO_records")) { \
        replot \
    } \
    else { \
        clear \
    } \
'

plot \
    ARG2 with dots lc rgb '#000000' notitle, \
    ARG1 with lines linewidth 4 lc rgb '#FF0000' notitle

bind 'Close' 'exit'
bind 'End' 'exit'

while (1) {
    pause 1

    @safeReplot
}
