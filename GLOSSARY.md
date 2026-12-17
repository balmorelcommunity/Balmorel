# Balmorel

Balmorel is an open-source energy system optimisation model, written in GAMS. It finds the least-cost investment and operation of electricity, heat and other energy commodities across interconnected regions.

## Project structure

**Framework**:
The model code, addons and tools of Balmorel, which every scenario runs on.
_Avoid_: model repo, code

**Base data**:
The dataset in `base` that every scenario falls back on, kept in a separate repository from the framework.
_Avoid_: data repo, master data, input data

**Preprocessing tool**:
Anything that turns raw data, such as statistics, technology catalogues or weather data, into the .inc files of base data or of a scenario, e.g. an Excel workbook, a Snakemake pipeline or a Python script.
_Avoid_: preprocessing framework, data pipeline

**Base**:
The `base` folder, which holds the reference model, addons and data that every scenario falls back on.
_Avoid_: master model, default folder

**Scenario**:
A folder next to `base` with its own `model`, `data` and `simex` folders. It contains only the files that differ from base.
_Avoid_: case, run folder, project

**Addon**:
An optional module of equations and data that extends the core model and is switched on or off per scenario, e.g. the hydrogen addon.
_Avoid_: extension, plugin, module

**Simex**:
The folder in a scenario that holds results one run exports for a later run to read.
_Avoid_: export folder

## Geography

**Country**:
The coarsest geographical level, made up of regions.

**Region**:
A part of a country where electricity supply must equal demand. Electricity is transmitted between regions, and a region often matches a bidding zone.
_Avoid_: node, zone

**Area**:
The finest geographical level, inside a region, where technologies are located and heat supply must equal demand.
_Avoid_: district, zone

## Time

**Year**:
A model year, such as 2030, that the energy system is optimised for.

**Season**:
One of the equal subdivisions of a year. In the standard data, a season is one week.
_Avoid_: week, period

**Selected season**:
A season that a run optimises. The rest of the year is represented through the season weights of the selected seasons.
_Avoid_: simulated season, representative week, time slice

**Season weight**:
How much of the year a selected season stands for, relative to the other selected seasons. Only the ratios between season weights matter.
_Avoid_: season length

**Time period**:
One of the equal subdivisions of a season. In the standard data, a time period is one hour.
_Avoid_: hour, time step, term

**Selected time period**:
A time period that a run optimises. The same time periods are selected in every selected season.
_Avoid_: time step, time slice

**Time period spacing**:
The real hours from one selected time period to the next, e.g. 3 when every third hour is selected.
_Avoid_: step length, chronological hours

**Season scale-up**:
The factor that stretches the change in storage content over a selected season to the real time until the next selected season.
_Avoid_: season size, number of weeks represented

## Modelling

**Technology**:
A type of generation, conversion or storage unit, such as a wind turbine, a combined heat and power plant or a heat storage.
_Avoid_: plant, unit, generator

**Fuel**:
An energy input that technologies use, including non-combustible resources such as wind, sun and water.
_Avoid_: energy source, resource

**Capacity expansion run**:
A run in which Balmorel optimises capacities (investments and decommissioning) as well as how to operate it during the selected seasons and time periods.
_Avoid_: investment run

**Operational run**:
A least-cost optimisation of energy system operation with investment capacities fixed, based on the results of an earlier Capacity Expansion run. It may be performed at a higher temporal resolution or across different weather years.
_Avoid_: dispatch run, simulation run
