This project is a simulation of a bank where customers are served by tellers. It looks at how long customers have to wait and how much time they spend in the bank. The program 
compares two systems: one where all customers wait in a single line for any available teller, and another where each teller has their own separate line.

                                      How to Run
                      First, compile the code using
                           gcc qsim.c
                           then type 
                           ./qsim <number of customers> <number of tellers> <simulation time in minutes> <average service time in minutes>

                Example
                gcc qsim.c
                ./qSim 100 4 60 2.3
                The output of this input is ::
                Total number of customers 100
                Total number of tellers 4
                Average time in bank 193.968451 seconds (3.232808 mins)
                Stddev of time 96.203391 seconds (1.603390 mins)
                Max wait 235.888058 seconds (3.931468 mins)
                 Teller 1 : Service 3611.770013, Idle 168.850368 seconds, Customers served: 27
                 Teller 2 : Service 3210.282540, Idle 468.942289 seconds, Customers served: 25
                 Teller 3 : Service 3397.536668, Idle 222.162786 seconds, Customers served: 26
                 Teller 4 : Service 3257.207678, Idle 421.831111 seconds, Customers served: 22
                  Total teller service time: 13476.796899 seconds
                  Total teller idle time: 1281.786554 seconds

  While doing this Assignment I had several problem such implementing the qsim part I felt difficulties there and also GNU plot GNU plot I had never heared it before so I
  took the help of the internet there Me as well as my team members couldnot understand what is GNU plot so we took the help of the internet there.
 
