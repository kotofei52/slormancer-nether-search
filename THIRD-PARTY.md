# Third-party code

Headers kept unmodified in `include/` so the mod compiles from a clean clone without extra downloads.

| Here | Upstream | Version | License |
|---|---|---|---|
| `include/Aurie/shared.hpp` | [Aurie](https://github.com/AurieFramework/Aurie) `Aurie/source/framework/shared.hpp` | tag `v2.0.2` (`5c4839e`) | AGPL-3.0 |
| `include/FunctionWrapper/FunctionWrapper.hpp` | [YYToolkit](https://github.com/AurieFramework/YYToolkit) `YYToolkit/include/FunctionWrapper/` | `experimental` branch at `d5cc007` | AGPL-3.0 |
| `include/YYToolkit/` | [YYToolkit](https://github.com/AurieFramework/YYToolkit) `YYToolkit/source/YYTK/Shared/` | `experimental` branch at `d5cc007` | AGPL-3.0 |
| `include/SlormAPI/` | [SlormAPI](https://github.com/tsotsas/SlormAPI) `source/SlormAPI_Interface.hpp`, `source/Json.hpp` | `v2.1.0` (`f637f21`) | AGPL-3.0 |

The YYToolkit headers must match the YYToolkit build the mod runs on. Release v5.0.0c was built from the `experimental` branch, and its headers are not the ones on the default branch.

Not kept in the repo and not shipped: the Aurie, YYToolkit and SlormAPI DLLs. Players install them with [SlormAPI](https://github.com/tsotsas/SlormAPI)'s installer, or any other Aurie loader.
