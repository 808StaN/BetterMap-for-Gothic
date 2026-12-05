# Third-party notices

- [Union API](https://gitlab.com/union-framework/union-api/-/tree/167c5573653a8d89c1fee01865b1ac4502935e3f), BSD-3-Clause. This project uses its pinned dependency build for Microsoft Detours, not a separately installed UnionAPI.dll.
- [Gothic API](https://gitlab.com/union-framework/gothic-api/-/tree/6e554b0acb199c9544037fb7136e07fad44a2fc4), BSD-3-Clause per the root license and [relicensing record](https://gitlab.com/union-framework/gothic-api/-/commit/9b2a0fcf5e5c2242cb6ab6e9ab6d996fc1197776); some headers have legacy GPL banners. The build uses a generated subset of `zGothicAPI.cpp`, omitting its automatic RTTI patch.
- [Microsoft Detours](https://github.com/microsoft/Detours), MIT. Linked statically from the pinned Union API submodule. The license is included in binary packages.
- The Union runtime and Gothic game files are not included. Other repositories cited in the [research notes](docs/research.md) are references, not vendored source or assets.
