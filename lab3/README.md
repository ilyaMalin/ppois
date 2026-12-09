# LAB #3 Airoport system

### Lab 3 class model

The table counts declared fields and public methods in the corresponding headers. Constructors and destructors are included in the method count.

| Class | Fields | Methods | Associations (related classes) |
| ---- | ----- | ----- | ---- |
| airTrafficController | 3 | 3 | runway |
| airlinePartner | 3 | 2 | — |
| airport | 5 | 4 | — |
| airportSystem | 6 | 4 | airport, timetable, billingService, notificationService, hangar, flight, airlinePartner, plane |
| analyticsReport | 3 | 2 | — |
| baggage | 4 | 2 | — |
| baggageClaim | 3 | 3 | — |
| billingService | 2 | 1 | airlinePartner |
| boardingController | 1 | 1 | flight, gate, passenger, boardingPass |
| boardingPass | 4 | 2 | — |
| borderControlService | 3 | 1 | passportControl, customsControl |
| cabin | 1 | 4 | — |
| cargoManifest | 3 | 2 | — |
| cargoPlane | 3 | 3 | plane |
| checkInDesk | 3 | 2 | passenger, baggage |
| cockpit | 1 | 2 | — |
| crewMember | 4 | 3 | — |
| crewScheduler | 2 | 2 | crewMember |
| customsControl | 3 | 2 | — |
| data | 4 | 6 | — |
| dispatchCenter | 3 | 2 | airport, weatherReport, flight, runway |
| emergencyResponse | 2 | 2 | — |
| flight | 6 | 6 | — |
| flightAttendant | 3 | 2 | — |
| flightSchedule | 2 | 2 | — |
| fuelDepot | 2 | 2 | — |
| gate | 4 | 3 | — |
| groundHandler | 2 | 1 | fuelDepot, baggageClaim |
| hangar | 2 | 4 | plane |
| lostAndFound | 2 | 2 | — |
| noiseMonitor | 3 | 1 | — |
| notificationService | 2 | 1 | flight |
| parkingLot | 4 | 2 | — |
| passenger | 4 | 3 | — |
| passengerPlane | 1 | 3 | plane, cabin |
| passportControl | 3 | 2 | — |
| pilot | 3 | 2 | — |
| plane | 7 | 8 | cabin, cockpit, data |
| reservationSystem | 1 | 3 | — |
| runway | 4 | 4 | — |
| securityCheckpoint | 3 | 3 | — |
| securityManager | 2 | 3 | securityCheckpoint |
| shuttleBus | 3 | 2 | — |
| slotCoordinator | 2 | 2 | — |
| terminal | 4 | 4 | — |
| ticket | 5 | 3 | — |
| timetable | 2 | 3 | flight |
| transitDesk | 2 | 1 | — |
| vipService | 3 | 1 | shuttleBus, passenger |
| weatherReport | 3 | 2 | — |

#### LAB #3 exceptions
- airportException
- flightNotFoundException
- invalidFlightDataException
- runwayOccupiedException
- gateUnavailableException
- passengerNotFoundException
- seatAlreadyTakenException
- baggageOverweightException
- invalidTicketException
- crewUnavailableException
- aircraftMaintenanceException
- fuelShortageException
- weatherRestrictionException
- securityAlertException

#### LAB #3 model statistics
| Metric | Value |
|---|---:|
| Declared types | 50 | 
| Fields  | 150 |
| Methods  | 130 | 
| Associations  | 37 |
| Specialized exceptions | 14 | 