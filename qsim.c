#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
struct Event;
struct teller;
struct customer;
typedef void(*Actionfunc)(struct Event *);
typedef struct customer
{
    int id;
    double arrivaltime,servicestarttime,serviceendtime;
    struct customer *next;
}customer;
typedef struct teller
{
   int id;
   double totalservicetime,totalidletime,freetime;
   int customerserved;
}teller;
typedef struct Event {
    double time;
    int kind; 
    customer *customer;
    teller *tellers;  
    int numtellers;
    Actionfunc action;
    struct Event *next;
} Event;
static Event *eventq = NULL;
static double *alltimes = NULL;
static double *allwaits = NULL;
static int timeindex = 0;
static int g_numcustomers = 0;
static double g_avgservice = 0.0;
void insert_event(Event **eventqptr, Event *e) {
    e->next = NULL;
    if (!*eventqptr || e->time < (*eventqptr)->time) {
        e->next = *eventqptr;
        *eventqptr = e;
        return;
    }
    Event *cur = *eventqptr;
    while (cur->next && cur->next->time <= e->time)
    {
    cur = cur->next;
    }
    e->next = cur->next;
    cur->next = e;
}
Event* popEvent(Event **eventqptr) {
    if (!*eventqptr) return NULL;
    Event *e = *eventqptr;
    *eventqptr = e->next;
    e->next = NULL;
    return e;
}
double mean(double arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) 
    {
         sum += arr[i];
    }
    return sum / n;
}
double stddev(double arr[], int n, double m) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        double d = arr[i] - m;
        sum += d * d;
    }
    return sqrt(sum / n);
}
double max_arr(double arr[], int n) {
    double m = arr[0];
    for (int i = 1; i < n; i++)
    {
         if (arr[i] > m) {
            m = arr[i];
         }
    }
    return m;
}
teller* find_earliest_teller(teller tellers[],int numtellers)
{
    int a=0;
    for (int i = 1; i < numtellers; i++)
    {
        if(tellers[i].freetime < tellers[a].freetime)
        {
              a=i;
        }
    }
    return &tellers[a];
}
void service_complete(struct Event *e) {
    customer *c = e->customer;
    double timeSpent = c->serviceendtime - c->arrivaltime;
    double wait = c->servicestarttime - c->arrivaltime;
    if (timeindex < g_numcustomers) {
        alltimes[timeindex] = timeSpent;
        allwaits[timeindex] = wait;
    }
    timeindex++;
}
    Event *create_event(double time, int kind, customer *c, teller *tellers, int numtellers, Actionfunc f) 
{
    Event *e = malloc(sizeof(Event));
    e->time = time;
    e->kind = kind;
    e->customer = c;
    e->tellers = tellers;
    e->numtellers = numtellers;
    e->action = f;
    e->next = NULL;
    return e;
}
void customer_arrival(struct Event *e) {
    customer *c = e->customer;
    teller *tellers = e->tellers;
    int numTellers = e->numtellers;

    teller *t = find_earliest_teller(tellers, numTellers);
    if (t->freetime > c->arrivaltime) {
        c->servicestarttime = t->freetime;
    } else {
        t->totalidletime += (c->arrivaltime - t->freetime);
        c->servicestarttime = c->arrivaltime;
    }

    double servicetime = 2.0 * g_avgservice * rand() / (double)RAND_MAX;
    c->serviceendtime = c->servicestarttime + servicetime;

    t->freetime = c->serviceendtime;
    t->totalservicetime += servicetime;
    t->customerserved++;

    Event *ev2 = create_event(c->serviceendtime, 1, c, tellers, numTellers, service_complete);
    insert_event(&eventq, ev2);
}
int main(int argc, char *argv[]) {  
    if (argc != 5) {
        printf(" %s customers tellers simulationtime averageservicetime\n", argv[0]);
        return 1;
    }
    int numcustomers = atoi(argv[1]);// here I took the reference from the internet so that to implement the qsim 
                                     // that was mentioned in the assignment
    int numtellers = atoi(argv[2]);
    double simtime = atof(argv[3]) * 60.0;         // minutes -> seconds
    double avgServicetime = atof(argv[4]) * 60.0;     // minutes -> seconds
     g_numcustomers = numcustomers;
    g_avgservice = avgServicetime;
    alltimes = malloc(sizeof(double) * numcustomers);
    allwaits = malloc(sizeof(double) * numcustomers);
    timeindex=0;
    customer **customers = malloc(sizeof(customer*) * numcustomers);
    for (int i = 0; i < numcustomers; i++) {
        double arr = simtime * rand() / (double)RAND_MAX;
        customers[i] = malloc(sizeof(customer));
        customers[i]->id = i + 1;
        customers[i]->arrivaltime = arr;
        customers[i]->servicestarttime = 0.0;
        customers[i]->serviceendtime = 0.0;
        customers[i]->next = NULL;
    }
    teller *tellers = malloc(sizeof(teller) * numtellers);
    for (int i = 0; i < numtellers; i++) {
        tellers[i].id = i + 1;
        tellers[i].freetime = 0.0;
        tellers[i].totalservicetime = 0.0;
        tellers[i].totalidletime = 0.0;
        tellers[i].customerserved = 0;
    }
    eventq = NULL;
    for (int i = 0; i < numcustomers; i++) {
        Event *e = create_event(customers[i]->arrivaltime, 0, customers[i], tellers, numtellers, customer_arrival);
        insert_event(&eventq, e);
    }
    while ((eventq) != NULL) {
        Event *cur = popEvent(&eventq);
        if (!cur) break;
        if (cur->action) cur->action(cur);
        free(cur);
    }
    int processed ;
    if (timeindex < numcustomers) 
    {
        processed = timeindex;
    } 
    else{
        processed = numcustomers;
    }
    double m = mean(alltimes, processed);
    double s = stddev(alltimes, processed, m);
    double mx = max_arr(allwaits, processed);
    printf("Total number of customers %d\n", numcustomers);
    printf("Total number of tellers %d\n", numtellers);
    printf("Average time in bank %f seconds (%f mins)\n", m, m/60.0);
    printf("Stddev of time %f seconds (%f mins)\n", s, s/60.0);
    printf("Max wait %f seconds (%f mins)\n", mx, mx/60.0);
    double totalservicetime = 0.0, totalidletime = 0.0;
    for (int i = 0; i < numtellers; i++) {
        totalservicetime += tellers[i].totalservicetime;
        totalidletime += tellers[i].totalidletime;
        printf("Teller %d : Service %f, Idle %f seconds, Customers served: %d\n",
               i+1, tellers[i].totalservicetime, tellers[i].totalidletime, tellers[i].customerserved);
    }
    printf("Total teller service time: %f seconds\n", totalservicetime);
    printf("Total teller idle time: %f seconds\n", totalidletime);
    for (int i = 0; i < numcustomers; i++)
    {
        free(customers[i]);
    }     
    free(customers);
    free(tellers);
    free(alltimes);
    free(allwaits);
     FILE *fp = fopen("output.dat", "a");
     if (fp == NULL) {
              printf("Error opening output file!\n");
              return 1;
     }
fprintf(fp, "%d %f\n", numtellers, m/60.0);
fclose(fp);

    return 0;
}