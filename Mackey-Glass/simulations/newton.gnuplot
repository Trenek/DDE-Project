set term wxt 0 size 800,600
set title 'Orbita Okresowa'
set xlabel 'x0'
set ylabel 'xN'
set pointsize 1.5
set grid

plot ARG1 with dots lc rgb '#000000' notitle

bind 'Close' 'exit'
bind 'End' 'exit'

while (1) {
    pause 1
    replot
}
