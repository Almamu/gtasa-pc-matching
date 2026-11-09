# A chained assignment stores its targets right to left

Family: order

**Symptom:** three zero stores to consecutive floats come out last member first (`[esi+0C0h]`, `[esi+0BCh]`,
`[esi+0B8h]`), with another member's store moved ahead of them, where Android assigns them one statement each in
declaration order (`CCamera::Init`, 5bc520: `m_fCarZoomBase`, `m_fCarZoomTotal`, `m_fCarZoomSmoothed`, the same for the
ped zooms).

**Try:** one chained assignment, `m_fCarZoomBase = m_fCarZoomTotal = m_fCarZoomSmoothed = 0.0f;`, which stores the rightmost
first. `CCam::Process_FollowCar_SA` reading `m_fCarZoomSmoothed` at `TheCamera+0xc0` confirmed the layout was Android's.
