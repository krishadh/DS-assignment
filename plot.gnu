set terminal pngcairo enhanced font 'Verdana,10'
set output 'average_time_vs_tellers.png'
set title 'Average Time in Bank vs Number of Tellers'
set xlabel 'Number of Tellers'
set ylabel 'Average Time in Bank (minutes)'
set grid
plot 'output.dat' using 1:2 with linespoints lw 2 title 'Single Queue System'
