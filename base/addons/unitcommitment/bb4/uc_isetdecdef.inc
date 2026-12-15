* UC Translated to BB4 by Juan Gea Bermúdez 2018.

SET UC_FUELS(FFF) 'Fuels with ramping constraints';
SET IGUC(G) "Unit commitment: the set of units participating in unit commitment";

PARAMETER ICOUNT_LEFT "Internal parameter to calculate amount of timesteps left. Relevant for minimum start up time and shut down options";
SCALAR ISCOUNT;
SCALAR ITPOS;
* Exogenously given UC technologies
IGUC(G)$(GDATA(G,'GDUC') EQ 1)=YES;

$ontext
* Automatic UC technology definition
LOOP (UC_TECH_TYPE,
   LOOP (UC_TECH_GROUP,
      LOOP (UC_FUELS,
         LOOP (G,
            if(((GDATA(G,'GDTYPE') = UC_TECH_TYPE_VALUE (UC_TECH_TYPE)) AND (GDATA(G,'GDTECHGROUP')=UC_TECH_GROUP_VALUE(UC_TECH_GROUP)) AND (GDATA(G,'GDFUEL') = UC_FUELS_VALUE(UC_FUELS))),
               IGUC(G)=YES;
            );
         );
      );
   );
);
$offtext  
* No UC in secondary combination technologies (redundant and could lead to errors):
$ifi %COMBTECH%==yes    IGUC(IGCOMB2)=NO;

$ifi not %PLANNED_MAINTENANCE%==yes $goto NO_PLANNED_MAINTENANCE
SET IGUCUTMAINT(GGG,SSS,SSS) "Internal set to assign for each GGG, SSS(first), the timesteps in SSS(second) linked to the minimum time off due to mainteinance" ;                                                                                                                                      ;

PARAMETER IUCHOURSINS(SSS) "Hours of the year represented by selected season S: season scale-up times the simulated hours in S";
IUCHOURSINS(S) = SSIZE(S)*SUM(T, CHRONOHOUR(S,T));

*IGUCUTMAINT CALCULATION
LOOP(IGUC$GDATA(IGUC,'GDPLANMAINT'),
LOOP(ISALIAS,
      ICOUNT_LEFT=GDATA(IGUC,'GDPLANMAINT');
      ISCOUNT=0;
      WHILE((ICOUNT_LEFT GT 0) AND (ICOUNT_LEFT/IUCHOURSINS(ISALIAS--ISCOUNT) GE 0.5),
         IGUCUTMAINT(IGUC,ISALIAS,ISALIAS--ISCOUNT)=YES;
         ICOUNT_LEFT= ICOUNT_LEFT - IUCHOURSINS(ISALIAS--ISCOUNT);
         ISCOUNT=ISCOUNT+1;
      );
   );
);

$label NO_PLANNED_MAINTENANCE


