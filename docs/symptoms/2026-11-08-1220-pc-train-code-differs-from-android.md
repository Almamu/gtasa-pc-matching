# PC's train code differs from Android's in places

Family: game

**Symptom:** Android's `train.cpp` gives the wrong instructions in these places. The asm shows how PC does them (#284):
- `RemoveRandomPassenger` (`6f6850`) returns at once while `CReplay::Mode == 1`, and it and `AddNearbyPedAsRandomPassenger`
  (`6f8170`) test `iSide == 1` (`cmp ebp, 1`) where Android has a plain `else` or `iSide != 0`.
- `AddNearbyPedAsRandomPassenger` has the plane distance as `fRightPlaneDist = -DotProduct(...)` (`fchs`), added to each
  ped's dot product. It tests `bJustGotOffTrain` before `bInVehicle` in both of its random-ped checks, guards the
  `CleanUpOldReference` with a null test, and passes the XYOffset seek's three statics (`86fc2c`, `86fc28`, `86fc30`)
  where Android has 1.0, 2.0, 2.0.
- `ProcessControl` (`6f86a0`): the derail speed is a 1.0 in `.data` at `8d4944`, with the shake at 0.95 times it, and the
  bend limit 0.996 is at `8d4940`. All three turn speed components are clamped to ±0.1 (Android zeroes x and y), and the
  buoyancy fraction is `1 - 0.05 * z / (max(step, 0.01) * mass * 0.008)`.
- `DoTrainGenerationAndRemoval` (`6f7900`) sets `bTrainPresent` before it walks the carriages, and clears `bAllFarAway`
  with an `if` rather than `&=`.

**Try:** write them as listed. In each passenger function, `m_NumPassengersOnTrain` is updated before
`m_pRandomPedForTrain` is stored.
