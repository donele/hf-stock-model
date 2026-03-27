# Legacy Stock Model

Legacy C++/Win32 codebase for generating intraday equity prediction signals and writing per-symbol stock parameters for multiple global markets.

This repository is centered on a DLL (`hfStockParams`) that computes signals, covariances, and portfolio weights, plus a console harness (`tsthf`) that orchestrates production and research runs.

## What This System Does

At a high level, the system:

1. Loads market microstructure data (quotes, trades, order book) and reference data from SQL + network tick stores.
2. Builds intraday features/signals (`OM` / `TM` / optional event-driven variants).
3. Computes rolling covariance structures and hedged predictors.
4. Produces next-day stock parameters/weights.
5. Persists outputs to SQL tables and optional binary/text files for downstream model fitting.

## Repository Layout

| Path | Type | Purpose |
|---|---|---|
| `HFStockParams/` | DLL project | Core engine: data access, signal calc, covariances, weighting, model fitting, output writers |
| `tsthf/` | EXE project | Run harness with multiple `main*` variants for production and research workflows |
| `hfStockModel.sln` | VS .NET 2003-era solution | Win32 build of `hfStockParams` + `tsthf` |
| `hfStockModel2005.sln` | VS2005 solution | Updated project files with Win32/x64 configurations |

## Build Targets

| Project | Output | Project file |
|---|---|---|
| `hfStockParams` | `hfStockParams.dll` + `hfStockParams.lib` | `HFStockParams/hfStockParams.vcproj`, `HFStockParams/hfStockParams2005.vcproj` |
| `tsthf` | `tsthf.exe` | `tsthf/tsthf.vcproj`, `tsthf/tsthf2005.vcproj` |

## External Dependencies

This code is not standalone. It assumes an internal trading environment.

| Dependency | Evidence in code | Notes |
|---|---|---|
| `OptionClasses.lib`, `OptionMath.lib`, `TickData.lib` | `*.vcproj` link settings | Required to compile both projects |
| `OptionPricer.lib`, `hfOptionForecast.lib`, `hfStockStrategy.lib`, `hfTradeSimulator.lib` | 2005 project files | Extra dependencies in VS2005 configs |
| ODBC DBs (`hfStock`, `hfStockEU`, `hfStockAsia`, `equityData`, etc.) | `ODBCConnection(..., "mercator1", "DBacc101")` throughout code | Hard-coded database host/user |
| Tick storage shares (UNC paths) | `\\smrc-*\\...` in `HFS.cpp`, `HFGetData.cpp`, `HFEvtSigCalc.cpp` | Internal file servers for tick/book data |
| Hard-coded output roots | `E:\\hfs\\...`, `F:\\hfs\\...` via constants and `output_drive()` | Expected directory topology on local drives |

## High-Level Architecture

```mermaid
flowchart LR
    A[tsthf.exe<br/>run harness] --> B[Shf(...)<br/>pipeline entrypoint]
    A --> C[smodel(...)<br/>offline model workflows]
    B --> D[HFGetData + SQL<br/>universe + tick sources]
    B --> E[GetDataFunc/GetEventDataFunc<br/>per-symbol data loading]
    E --> F[SigC<br/>feature + target construction]
    F --> G[HedgeC<br/>predictor hedging]
    G --> H[coVar<br/>rolling covariance windows]
    H --> I[HFWeights<br/>calcWeights()]
    I --> J[HFWrite<br/>DB + file outputs]
    C --> K[modelObj + TreeBoost<br/>fit/analyze/predict/bin]
    K --> J
```

## Core Runtime Pipeline (`Shf`)

`Shf` is the main exported production function in `HFStockParams/HFS.cpp`.

```cpp
void CALL_CONVENTION Shf(
    long* udate, long* ndts,
    long* useOm, long* useTm, long* useSm,
    long* Sflags);
```

### Stage Flow

```mermaid
sequenceDiagram
    participant R as Run harness (tsthf)
    participant P as Shf
    participant DB as SQL (ODBC)
    participant FS as Tick/File stores
    participant M as Sig/Cov/Weight engine

    R->>P: Shf(udate, ndts, useOm/useTm/useSm, Sflags)
    P->>DB: resolve market config + valid dates + universe
    P->>DB: read tickDataSources (data directories)
    loop for each date
        P->>DB: read day universe + stat chars (t, t-1, t-2, t+1)
        P->>FS: parallel per-symbol tick/book loads
        P->>M: SigC::getSignals()
        P->>M: HedgeC::hedgePredictors()
        loop each grid point
            P->>M: getPredictors/getPredictions/getErrorTargets
            P->>M: update rolling covariances
        end
        P->>M: calcWeights()
        P->>DB: write stock params + universe + status rows
        P->>FS: optional binary/text signal dumps
    end
```

### Time Grid and Windowing

| Parameter | Value in code | Effect |
|---|---|---|
| `GRID_INTERVAL` | `30` seconds | Main intraday sampling stride |
| `OM_FIT_DAYS` | `30` | 1-minute model covariance lookback |
| `TM_FIT_DAYS` | `70` | 10-minute model lookback |
| `FAC_FIT_DAYS` | `30` | Factor covariance lookback |
| `NUM_TIME_SLICES` | `13` | Sliced intraday covariance buckets |

## Model IDs (Sflags[0]) Used in `Shf`

| Model ID | Market / Universe |
|---|---|
| `101` | US combined equities |
| `105` | Canada (TSX + related venues) |
| `107` | Pan-European combined venues |
| `109` | Single European venue variant |
| `110` | Japan |
| `112` | Hong Kong |
| `113` | Australia |
| `114` | Korea |
| `115` | US CEFs |
| `116` | US preferreds |
| `117` | South Africa |
| `118` | Singapore |
| `119` | Taiwan |
| `120` | US ETFs |
| `121` | Brazil |
| `130` | Hong Kong warrants |

## Important Runtime Flags (`Sflags[]`)

The code uses a positional flag array instead of typed config objects.

| Index | Meaning | Observed usage |
|---|---|---|
| `0` | Model/market ID | Selects market logic and DB routing |
| `1` | Write filters | Controls `calcFiltersAndGsigs` write behavior |
| `2` | Write weights to DB at end | Final `writeWtsToDBNew()` |
| `3` | Add 60m signals | Set by harness; legacy behavior |
| `4` | Write weights each day | Daily writes + `stockParamsOK` updates |
| `5` | OOS mode | Harness-level run mode |
| `6` | Debug DB mode | Routes writes to `*_debug` databases |
| `7` | Tree calc toggle | Documented in comments |
| `8` | Tree write toggle | Documented in comments |
| `9` | Tree OOS correlation | Documented in comments |
| `10` | Binary/txt output start date | Also gates MI-style computations in `Shf` |
| `13` | Research/experiment selector | Changes model variants and directories |
| `16` | Output drive selector | `0=E`, `1=F`, `2=L` (`output_drive`) |
| `20` | Thread count | Used for per-symbol parallel loading |
| `21` | Use primary exchange ticker | Passed into `SigC` |
| `23` | Text sampling period | Overrides default 300s if `>=30` |
| `24` | EU venue selector (model 109) | Picks one exchange bucket |
| `30` | Event-data mode | Enables `GetEventDataFunc` + event dirs |
| `31` | MI-study toggle in harness comments | Not materially consumed in current `Shf` path |

## Output Surfaces

### SQL Tables

| Table | Role |
|---|---|
| `stockParams1bySymbol` | Main per-symbol intraday parameter output |
| `stockParams1bySymbolSprd` | Spread-oriented variant |
| `hfUniverse` | Daily universe and stock characteristics |
| `stockParamsOK` | Run-level health/status row for expected vs actual output |

### File Outputs

| Output family | Typical root |
|---|---|
| Binary signals | `?:\hfs\binSigs\...` or `?:\hfs\resBinSigs\...` |
| Event binary signals | `?:\hfs\eventBinSigsNew\...` |
| Text signal dumps | `?:\hfs\TxtSigs\...` |
| Event text signals | `?:\hfs\eventTxtSigs\...` |
| Model stats/preds | `?:\hfs\statDir\...`, `?:\hfs\resStatDir\...`, `?:\hfs\eventStatDir\...` |

## File-to-Module Map

| File | Responsibility |
|---|---|
| `HFStockParams/HFS.cpp` | Primary production pipeline (`Shf`), market routing, multithread orchestration |
| `HFStockParams/HFGetData.cpp` | Index/futures return loading, data-source resolution |
| `HFStockParams/HFSignals.cpp` | Quote/trade/book feature engineering |
| `HFStockParams/HFHedge.cpp` | Hedging logic (Northfield integrations) |
| `HFStockParams/HFCovs.cpp` | Covariance updates/helpers |
| `HFStockParams/HFWeights.cpp` | Weight estimation from covariances |
| `HFStockParams/HFWrite.cpp` | SQL/file persistence of outputs |
| `HFStockParams/HFFilters.cpp` | Market filters/global signal preprocessing |
| `HFStockParams/HFEventSignalCalcs.cpp`, `HFStockParams/HFEvtSigCalc.cpp` | Event-driven signal extraction |
| `HFStockParams/HFTrees.cpp`, `HFStockParams/HFCatTrees.cpp`, `HFStockParams/HFSTree.cpp`, `HFStockParams/HFTrees.h` | Tree/boost model implementation and DB IO |
| `HFStockParams/HFModel.cpp` | Offline model workflows: fit/analyze/predict/bin/lin-pred rewrites |
| `HFStockParams/HFLin.cpp` | Linear model workflow |
| `HFStockParams/HFNet.cpp` | Neural-net workflow (legacy) |
| `HFStockParams/HFMath.cpp` | Numerical routines (optimization/cholesky/etc.) |
| `HFStockParams/HFUtils.cpp` | Memory/date/file helpers |
| `HFStockParams/HFTrades.cpp`, `HFStockParams/HFSim.cpp` | Trade and simulation utilities |
| `tsthf/tst.cpp` | Harness with production-style and research-style entry functions |

## `tsthf` Entry Points

`tsthf/tst.cpp` contains several `main*` variants (`mainPRODBM`, `mainPRODEU`, `mainPRODASIA`, research test mains).  
The currently compiled `main()` in this repository is a non-production harness and currently executes one active `Shf(...)` call for model `120` (US ETF) with most other blocks commented out.

## Build Notes

### Legacy Solutions

| Solution | Visual Studio generation |
|---|---|
| `hfStockModel.sln` | VS .NET 2003-era (`Format Version 8.00`) |
| `hfStockModel2005.sln` | VS2005 (`Format Version 9.00`) |

### Typical Build Flow

1. Open one of the `.sln` files in a compatible Visual Studio toolset.
2. Ensure external include/lib roots (`OptionLibs`, related sibling repos) are available at expected relative paths.
3. Build `hfStockParams` first (DLL/lib), then `tsthf`.
4. Run `tsthf.exe` only in an environment with:
   - working ODBC DSNs/credentials
   - reachable SQL host(s)
   - mounted tick-data network shares
   - expected `E:/F:/L:` output directory structure

## Operational Caveats

- Environment-coupled: hard-coded DB host/user/password and network paths.
- Windows-specific assumptions: Win32 project files, UNC roots, drive-letter outputs.
- Legacy config style: magic-number `Sflags[]` instead of typed config.
- Production safety risk: write paths perform deletes before inserts on output tables.
- No self-contained test suite in this repository.

## Modernization Opportunities

1. Replace `Sflags[]` with named config struct + schema validation.
2. Externalize DB credentials, data roots, and output roots to env/config files.
3. Introduce reproducible local run mode (mock DB + fixture tick inputs).
4. Add targeted tests for signal validity, covariance updates, and DB writes.
5. Split `HFS.cpp` monolith into typed pipeline stages for maintainability.
