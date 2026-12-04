PARAMETERS
IEV_BEV_available(Y,S,T,RRR)               * BEVs in charger
IEV_PHEV_available(Y,S,T,RRR)              * PHEVs in charger
IEV_BEV_return(Y,S,T,RRR)                  * BEVs returning to the charger
IEV_BEV_leave(Y,S,T,RRR)                   * BEVs leaving the charger
IEV_PHEV_return(Y,S,T,RRR)                 * PHEVs returning to the charger
IEV_PHEV_leave(Y,S,T,RRR)                  * PHEVs leaving the charger
IEV_BEV_available_first(Y,S,T,RRR)         * BEVs in charger in first timestep every year
IEV_PHEV_available_first(Y,S,T,RRR)        * PHEVs in charger in first timestep every year
IEV_BEV_outofbounds(Y,S,T,RRR)             * True if EV_available went out of bounds. Negative is lower bound and positive is upper bound.
IEV_PHEV_outofbounds(Y,S,T,RRR)            * True if EV_available went out of bounds. Negative is lower bound and positive is upper bound.
;

* If available_first is not calculated in season_calc, use from max avail.
$ifi not %EV_season_calc%==yes IEV_BEV_available_first(Y,S,T,IR)$(ORD(S) EQ 1 AND ORD(T) EQ 1 AND IHASBEV(IR)) = EV_BEV_available(Y,IR);
$ifi not %EV_season_calc%==yes IEV_PHEV_available_first(Y,S,T,IR)$(ORD(S) EQ 1 AND ORD(T) EQ 1 AND IHASPHEV(IR)) = EV_PHEV_available(Y,IR);

*-------------------------------------------------*
* Season Calculation - Used if S01 is not in simulation, then EV_BEV_avilable and EV_PHEV_available will be calculated to the first season in the simulation.
* This is usefull in simulations where the profile is rapdidly changing over the first seasons.
* Only usefull when interseasonal, else its extra computational time for no gain.

$ifi not %EV_season_calc%==yes $goto NO_EV_season_calc

PARAMETERS
IEV_BEV_return_scalc(Y,SSS,TTT,RRR)                  * BEVs returning to the charger. Used in EV_season_calc
IEV_BEV_leave_scalc(Y,SSS,TTT,RRR)                   * BEVs leaving the charger. Used in EV_season_calc
IEV_PHEV_return_scalc(Y,SSS,TTT,RRR)                 * PHEVs returning to the charger. Used in EV_season_calc
IEV_PHEV_leave_scalc(Y,SSS,TTT,RRR)                  * PHEVs leaving the charger. Used in EV_season_calc
IEV_BEV_available_scalc(Y,SSS,TTT,RRR)               * BEVs in charger up to sim start
IEV_PHEV_available_scalc(Y,SSS,TTT,RRR)              * PHEVs in charger up to sim start
Scounter(S)                                          * Numerical value of S
Tcounter(T)                                          * Numerical value of T
;
* Making T to a numerical value
LOOP(T,
    LOOP(TTT,
        IF(SAMEAS(T, TTT), 
            Tcounter(T) = ORD(TTT);
        );
    );
);
LOOP(S,
    LOOP(SSS,
        IF(SAMEAS(S, SSS), 
            Scounter(S) = ORD(SSS);
        );
    );
);


* First hour in first season outside loop.
IEV_BEV_available_scalc(Y,SSS,TTT,IR)$(ORD(SSS) EQ 1 AND ORD(TTT) EQ 1 AND IHASBEV(IR)) = EV_BEV_available(Y,IR) + EV_BEV_available(Y,IR) * EV_BEV_leave_profile(Y,SSS,TTT,IR);
IEV_PHEV_available_scalc(Y,SSS,TTT,IR)$(ORD(SSS) EQ 1 AND ORD(TTT) EQ 1 AND IHASPHEV(IR)) = EV_PHEV_available(Y,IR) + EV_PHEV_available(Y,IR) * EV_PHEV_leave_profile(Y,SSS,TTT,IR);

* Creating loop, to ensure it goes through all timesteps
* The running number of EVs is carried in small (Y,RRR) parameters, so each step does not read and
* write the large IEV_*_available_scalc(Y,SSS,TTT,RRR) in the same statement (that costs work
* proportional to the whole parameter in every step). Same arithmetic and result as before.
PARAMETERS
IEV_BSCCUR(Y,RRR)                                    * Running number of BEVs in charger in EV_season_calc
IEV_PSCCUR(Y,RRR)                                    * Running number of PHEVs in charger in EV_season_calc
;
LOOP(S$(ORD(S) EQ 1),
    LOOP(SSS$(ORD(SSS) LE Scounter(S)),
* Making these calculations and S loop before the rest for computational time
* Calculating the return and leave of EVs up to first season in simulation
        IEV_BEV_return_scalc(Y,SSS,TTT,IR)$(IHASBEV(IR)) = EV_BEV_available(Y,IR) * EV_BEV_return_profile(Y,SSS,TTT,IR);
        IEV_BEV_leave_scalc(Y,SSS,TTT,IR)$(IHASBEV(IR)) = EV_BEV_available(Y,IR) * EV_BEV_leave_profile(Y,SSS,TTT,IR);

        IEV_PHEV_return_scalc(Y,SSS,TTT,IR)$(IHASPHEV(IR)) = EV_PHEV_available(Y,IR) * EV_PHEV_return_profile(Y,SSS,TTT,IR);
        IEV_PHEV_leave_scalc(Y,SSS,TTT,IR)$(IHASPHEV(IR)) = EV_PHEV_available(Y,IR) * EV_PHEV_leave_profile(Y,SSS,TTT,IR);
        LOOP(TTT,
* First hour of first season: start from the value set above
            IF(ORD(SSS) EQ 1 AND ORD(TTT) EQ 1,
                IEV_BSCCUR(Y,IR) = IEV_BEV_available_scalc(Y,SSS,TTT,IR);
                IEV_PSCCUR(Y,IR) = IEV_PHEV_available_scalc(Y,SSS,TTT,IR);
            ELSE
* Otherwise add returning/leaving to the previous hour (for the first hour of a season: last hour of last season)
                IEV_BSCCUR(Y,IR)$(IHASBEV(IR)) = IEV_BSCCUR(Y,IR) + IEV_BEV_return_scalc(Y,SSS,TTT,IR) + IEV_BEV_leave_scalc(Y,SSS,TTT,IR);
                IEV_PSCCUR(Y,IR)$(IHASPHEV(IR)) = IEV_PSCCUR(Y,IR) + IEV_PHEV_return_scalc(Y,SSS,TTT,IR) + IEV_PHEV_leave_scalc(Y,SSS,TTT,IR);
                IEV_BEV_available_scalc(Y,SSS,TTT,IR)$(IHASBEV(IR)) = IEV_BSCCUR(Y,IR);
                IEV_PHEV_available_scalc(Y,SSS,TTT,IR)$(IHASPHEV(IR)) = IEV_PSCCUR(Y,IR);
            );
        );
    );
);

* The available in first hour, is the available for the previous hour, due to it later getting +/- return/leave EVs.

LOOP(T$(ORD(T) EQ 1),
    LOOP(TTT,
        LOOP(S$(ORD(S) EQ 1),
            LOOP(SSS$(ORD(SSS) EQ Scounter(S)),
* If first simulation timestep is T001 and not S01, then available first hour is available last hour last season
                IF(Tcounter(T) EQ 1 AND ORD(TTT) EQ CARD(TTT) AND Scounter(S) GT 1,
                    IEV_BEV_available_first(Y,S,T,IR)$(IHASBEV(IR)) = IEV_BEV_available_scalc(Y,SSS-1,TTT,IR);
                    IEV_PHEV_available_first(Y,S,T,IR)$(IHASPHEV(IR)) = IEV_PHEV_available_scalc(Y,SSS-1,TTT,IR);
                );
* If first simulation timestep is T001 S01, then available is max available
                IF(Tcounter(T) EQ 1 AND Scounter(S) EQ 1,
                    IEV_BEV_available_first(Y,S,T,IR)$(IHASBEV(IR)) = EV_BEV_available(Y,IR);
                    IEV_PHEV_available_first(Y,S,T,IR)$(IHASPHEV(IR)) = EV_PHEV_available(Y,IR);
                );
* If first simulation timestep is not T001, then use T-1 as available.
                IF(Tcounter(T) EQ ORD(TTT) AND ORD(TTT) GT 1,
                    IEV_BEV_available_first(Y,S,T,IR)$(IHASBEV(IR)) = IEV_BEV_available_scalc(Y,SSS,TTT-1,IR);
                    IEV_PHEV_available_first(Y,S,T,IR)$(IHASPHEV(IR)) = IEV_PHEV_available_scalc(Y,SSS,TTT-1,IR);
                );
            );
        );
    );
);


* Cleaning not used Parameters in simulation
IEV_BEV_return_scalc(Y,SSS,TTT,IR) = 0;
IEV_BEV_leave_scalc(Y,SSS,TTT,IR) = 0;
IEV_PHEV_return_scalc(Y,SSS,TTT,IR) = 0;
IEV_PHEV_leave_scalc(Y,SSS,TTT,IR) = 0;
IEV_BEV_available_scalc(Y,SSS,TTT,IR) = 0;
IEV_PHEV_available_scalc(Y,SSS,TTT,IR) = 0;
OPTION KILL=IEV_BSCCUR, KILL=IEV_PSCCUR;

$label NO_EV_season_calc
*-------------------------------------------------*
* Normalization


$ifi not %EV_normalization%==yes  $goto NO_EV_normalization
* If normilzation is activated but all timesteps is activated, skip to reduce computational time.
PARAMETERS

IEV_BEV_leave_profile(Y,S,T,RRR)           * Placeholder for normalization
IEV_BEV_return_profile(Y,S,T,RRR)          * Placeholder for normalization
IEV_PHEV_leave_profile(Y,S,T,RRR)          * Placeholder for normalization
IEV_PHEV_return_profile(Y,S,T,RRR)         * Placeholder for normalization
$ifi not %EV_season_calc%==yes Tcounter(T)                                * Numerical value of T
;
if (CARD(T) = 168,
* If T = T001*T168, and normalization is yes, then dont normalize.
else
$ifi %EV_season_calc%==yes $goto EV_season_calc2
* Making T to a numerical value
    LOOP(T,
        LOOP(TTT,
            IF(SAMEAS(T, TTT), 
                Tcounter(T) = ORD(TTT);
            );
        );
    );
$label EV_season_calc2
* Normalise for all chosen Years, Seasons and T in one pass.
* (These statements used to sit in LOOP(TTT$T(TTT), ...), but they do not depend on TTT,
*  so the loop repeated the same computation CARD(T) times with the same result.)
* If there is only 1 time step chosen. Normalized by total amount of time
        IEV_BEV_leave_profile(Y,S,T,IR)$(CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS, EV_BEV_leave_profile(Y,S,ITTTALIAS,IR))/CARD(ITTTALIAS);
        IEV_BEV_return_profile(Y,S,T,IR)$(CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS, EV_BEV_return_profile(Y,S,ITTTALIAS,IR))/CARD(ITTTALIAS);
        IEV_PHEV_leave_profile(Y,S,T,IR)$(CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS, EV_PHEV_leave_profile(Y,S,ITTTALIAS,IR))/CARD(ITTTALIAS);
        IEV_PHEV_return_profile(Y,S,T,IR)$(CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS, EV_PHEV_return_profile(Y,S,ITTTALIAS,IR))/CARD(ITTTALIAS);
* If its the last timestep and not the only time step. Normalized by the difference from the very last time and current time. Normalized by the range + 1, to include both start and end step.
        IEV_BEV_leave_profile(Y,S,T,IR)$(ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)), EV_BEV_leave_profile(Y,S,ITTTALIAS,IR))/(CARD(TTT) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) + 1);
        IEV_BEV_return_profile(Y,S,T,IR)$(ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)), EV_BEV_return_profile(Y,S,ITTTALIAS,IR))/(CARD(TTT) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) + 1);
        IEV_PHEV_leave_profile(Y,S,T,IR)$(ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)), EV_PHEV_leave_profile(Y,S,ITTTALIAS,IR))/(CARD(TTT) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) + 1);
        IEV_PHEV_return_profile(Y,S,T,IR)$(ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)), EV_PHEV_return_profile(Y,S,ITTTALIAS,IR))/(CARD(TTT) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) + 1);
* If its the first time step and not the only time step. Normalized by the counter ITTTALIAS.
        IEV_BEV_leave_profile(Y,S,T,IR)$(ORD(T) EQ 1 AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_BEV_leave_profile(Y,S,ITTTALIAS,IR))/(Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2));
        IEV_BEV_return_profile(Y,S,T,IR)$(ORD(T) EQ 1 AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_BEV_return_profile(Y,S,ITTTALIAS,IR))/(Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2));
        IEV_PHEV_leave_profile(Y,S,T,IR)$(ORD(T) EQ 1 AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_PHEV_leave_profile(Y,S,ITTTALIAS,IR))/(Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2));
        IEV_PHEV_return_profile(Y,S,T,IR)$(ORD(T) EQ 1 AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_PHEV_return_profile(Y,S,ITTTALIAS,IR))/(Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2));
* If its not the first, last or only time step. Normalized by the difference from last time and current time. UB+1 and LB-1 due to constraint being LE/GE and not LT/GT, and therefor need to include start/end T..
        IEV_BEV_leave_profile(Y,S,T,IR)$(NOT ORD(T) EQ 1 AND NOT ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) AND ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_BEV_leave_profile(Y,S,ITTTALIAS,IR))/(((Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2)) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)) + 1);
        IEV_BEV_return_profile(Y,S,T,IR)$(NOT ORD(T) EQ 1 AND NOT ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASBEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) AND ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_BEV_return_profile(Y,S,ITTTALIAS,IR))/(((Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2)) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)) + 1);
        IEV_PHEV_leave_profile(Y,S,T,IR)$(NOT ORD(T) EQ 1 AND NOT ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) AND ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_PHEV_leave_profile(Y,S,ITTTALIAS,IR))/(((Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2)) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)) + 1);
        IEV_PHEV_return_profile(Y,S,T,IR)$(NOT ORD(T) EQ 1 AND NOT ORD(T) EQ CARD(T) AND NOT CARD(T) EQ 1 AND IHASPHEV(IR)) = SUM(ITTTALIAS$(ORD(ITTTALIAS) GE (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1) AND ORD(ITTTALIAS) LE (Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2))), EV_PHEV_return_profile(Y,S,ITTTALIAS,IR))/(((Tcounter(T) + FLOOR((Tcounter(T+1) - Tcounter(T) - 1)/2)) - (Tcounter(T-1) + FLOOR((Tcounter(T) - Tcounter(T-1) - 1)/2) + 1)) + 1);


* Replace data with the internal normalized parameters
    EV_BEV_leave_profile(Y,S,T,IR) = IEV_BEV_leave_profile(Y,S,T,IR);
    EV_BEV_return_profile(Y,S,T,IR) = IEV_BEV_return_profile(Y,S,T,IR);
    EV_PHEV_leave_profile(Y,S,T,IR) = IEV_PHEV_leave_profile(Y,S,T,IR);
    EV_PHEV_return_profile(Y,S,T,IR) = IEV_PHEV_return_profile(Y,S,T,IR);
    
* Cleaning not used Parameters in simulation
    IEV_BEV_leave_profile(Y,S,T,RRR) = 0;
    IEV_BEV_return_profile(Y,S,T,RRR) = 0;
    IEV_PHEV_leave_profile(Y,S,T,RRR) = 0;
    IEV_PHEV_return_profile(Y,S,T,RRR) = 0;
    EV_BEV_leave_profile(YYY,SSS,TTT,RRR)$((NOT Y(YYY)) OR (NOT IR(RRR)) OR (NOT S(SSS)) OR (NOT T(TTT))) = 0;
    EV_BEV_return_profile(YYY,SSS,TTT,RRR)$((NOT Y(YYY)) OR (NOT IR(RRR)) OR (NOT S(SSS)) OR (NOT T(TTT))) = 0;
    EV_PHEV_leave_profile(YYY,SSS,TTT,RRR)$((NOT Y(YYY)) OR (NOT IR(RRR)) OR (NOT S(SSS)) OR (NOT T(TTT))) = 0;
    EV_PHEV_return_profile(YYY,SSS,TTT,RRR)$((NOT Y(YYY)) OR (NOT IR(RRR)) OR (NOT S(SSS)) OR (NOT T(TTT))) = 0;
);



$label NO_EV_normalization

*-------------------------------------------------*
* Internal parameters which should be in this file


* Amount of returning and leaving EVs
IEV_BEV_return(Y,S,T,IR)$(IHASBEV(IR)) = EV_BEV_available(Y,IR) * EV_BEV_return_profile(Y,S,T,IR);
IEV_BEV_leave(Y,S,T,IR)$(IHASBEV(IR)) = EV_BEV_available(Y,IR) * EV_BEV_leave_profile(Y,S,T,IR);

IEV_PHEV_return(Y,S,T,IR)$(IHASPHEV(IR)) = EV_PHEV_available(Y,IR) * EV_PHEV_return_profile(Y,S,T,IR);
IEV_PHEV_leave(Y,S,T,IR)$(IHASPHEV(IR)) = EV_PHEV_available(Y,IR) * EV_PHEV_leave_profile(Y,S,T,IR);





* Calculate amount of available EVs in each time step, chronologically over (S,T) for all Y and regions at once.
* The running state is kept in small (Y,RRR) parameters, so no statement reads the large parameter it writes to
* (such self-referencing assignments made the former scalar loop take hours).
*   INTERSEASONAL: start from available_first in the first season's first hour; the first hour of a later
*                  season continues from the last hour of the previous season.
*   INTRASEASONAL: every season starts from available_first in its first hour.

SET IEV_R(RRR) 'Regions with BEVs or PHEVs';
IEV_R(IR)$(IHASBEV(IR) OR IHASPHEV(IR)) = YES;
PARAMETERS
IEV_BCUR(Y,RRR)  'BEVs in charger in the current time step'
IEV_PCUR(Y,RRR)  'PHEVs in charger in the current time step'
IEV_TMP(Y,RRR)   'Temporary value'
;

LOOP((S,T),
* First hour: start value
$ifi %EV_INTERSEASONAL%==yes    IF(ORD(S) EQ 1 AND ORD(T) EQ 1,
$ifi not %EV_INTERSEASONAL%==yes IF(ORD(T) EQ 1,
        IEV_BCUR(Y,IEV_R) = IEV_BEV_available_first(Y,S,T,IEV_R);
        IEV_PCUR(Y,IEV_R) = IEV_PHEV_available_first(Y,S,T,IEV_R);
    );

* Add returning/leaving EVs
    IEV_BCUR(Y,IEV_R) = IEV_BCUR(Y,IEV_R) + IEV_BEV_return(Y,S,T,IEV_R) + IEV_BEV_leave(Y,S,T,IEV_R);
    IEV_PCUR(Y,IEV_R) = IEV_PCUR(Y,IEV_R) + IEV_PHEV_return(Y,S,T,IEV_R) + IEV_PHEV_leave(Y,S,T,IEV_R);

* Ensure there is never less than 0 EVs or more than EV_BEV_available/EV_PHEV_available. Cases this happend: Not all T used or bad profile
    IEV_BEV_outofbounds(Y,S,T,IEV_R)$(IEV_BCUR(Y,IEV_R) < 0) = -1;
    IEV_TMP(Y,IEV_R) = MIN(IEV_BEV_leave(Y,S,T,IEV_R) - IEV_BCUR(Y,IEV_R), 0);
    IEV_BEV_leave(Y,S,T,IEV_R)$(IEV_BCUR(Y,IEV_R) < 0) = IEV_TMP(Y,IEV_R);
    IEV_BCUR(Y,IEV_R)$(IEV_BCUR(Y,IEV_R) < 0) = 0;
    IEV_BEV_outofbounds(Y,S,T,IEV_R)$(IEV_BCUR(Y,IEV_R) > EV_BEV_available(Y,IEV_R)) = 1;
    IEV_TMP(Y,IEV_R) = MAX(IEV_BEV_return(Y,S,T,IEV_R) - (IEV_BCUR(Y,IEV_R) - EV_BEV_available(Y,IEV_R)), 0);
    IEV_BEV_return(Y,S,T,IEV_R)$(IEV_BCUR(Y,IEV_R) > EV_BEV_available(Y,IEV_R)) = IEV_TMP(Y,IEV_R);
    IEV_BCUR(Y,IEV_R)$(IEV_BCUR(Y,IEV_R) > EV_BEV_available(Y,IEV_R)) = EV_BEV_available(Y,IEV_R);

    IEV_PHEV_outofbounds(Y,S,T,IEV_R)$(IEV_PCUR(Y,IEV_R) < 0) = -1;
    IEV_TMP(Y,IEV_R) = MIN(IEV_PHEV_leave(Y,S,T,IEV_R) - IEV_PCUR(Y,IEV_R), 0);
    IEV_PHEV_leave(Y,S,T,IEV_R)$(IEV_PCUR(Y,IEV_R) < 0) = IEV_TMP(Y,IEV_R);
    IEV_PCUR(Y,IEV_R)$(IEV_PCUR(Y,IEV_R) < 0) = 0;
    IEV_PHEV_outofbounds(Y,S,T,IEV_R)$(IEV_PCUR(Y,IEV_R) > EV_PHEV_available(Y,IEV_R)) = 1;
    IEV_TMP(Y,IEV_R) = MAX(IEV_PHEV_return(Y,S,T,IEV_R) - (IEV_PCUR(Y,IEV_R) - EV_PHEV_available(Y,IEV_R)), 0);
    IEV_PHEV_return(Y,S,T,IEV_R)$(IEV_PCUR(Y,IEV_R) > EV_PHEV_available(Y,IEV_R)) = IEV_TMP(Y,IEV_R);
    IEV_PCUR(Y,IEV_R)$(IEV_PCUR(Y,IEV_R) > EV_PHEV_available(Y,IEV_R)) = EV_PHEV_available(Y,IEV_R);

    IEV_BEV_available(Y,S,T,IEV_R)  = IEV_BCUR(Y,IEV_R);
    IEV_PHEV_available(Y,S,T,IEV_R) = IEV_PCUR(Y,IEV_R);
);
OPTION KILL=IEV_BCUR, KILL=IEV_PCUR, KILL=IEV_TMP;



*Option here to make grid loss for either load or unload. Currently there is no loss on ELEC_STO and therefor not on EV, else it would create unfair competition
Parameters
EV_DISTLOSSLOAD(RRR)
EV_DISTLOSSUNLOAD(RRR)
;
*EV_DISTLOSSLOAD(IR)=DISLOSS_E(IR);
* 0 for now due to electrical storage is 0.
EV_DISTLOSSLOAD(IR)=0;
EV_DISTLOSSUNLOAD(IR)=0;


