# Refactored FFTA US source

This snapshot contains 5,475 accepted modules across 5,284 C files. Each module's complete output range matched the US retail ROM. Pure C accounts for 5,371 modules and 1,139,330 original bytes. Mixed C/ASM accounts for 104 modules and 60,938 original bytes. The totals include recognized vendor code and attributed upstream imports.

| Lookup | Contents |
| --- | --- |
| [Source index](source-index.json) | Module, ROM offset, GBA address, original length, representation, repository-relative source path and SHA-256 of source and matched range. Relocated modules carry their runtime address where recorded. |
| [Address index](address-index.csv) | 5,618 named entries from the integration report, including secondary entries and owned ranges. Each row resolves to its module and C file. |
| [Symbol map](symbols.json) | 9,269 address records with recorded names and confidence. Conflicting names are retained as alternatives. |
| [Source tree](src/) | Reconstructed source arranged by subsystem. Shared implementations can serve several indexed ranges. |
| [External dependencies](external-dependencies.json) | Exact upstream revisions and file hashes for source wrappers. Headers and module-specific linker bindings accompany the source. |
| [Unmatched candidates](../undone/index.json) | Address-indexed work in progress outside the accepted totals. |

The integration baseline is `36f0ffe27ec33270f9fc9349cbfa1d55929cb474`. At publication, each indexed module was checked against both its recorded source hash and the corresponding bytes of the retail ROM and accepted 16 MiB image. The full integration image includes other ranges with known differences from retail. The [older standalone build](../config/completed-build.json) has its own selection and validation report.

The index retains per-module provenance where recorded, including [shubshub/fftadecomp](https://github.com/shubshub/fftadecomp) and vendor sources. A missing origin field indicates unrecorded attribution. Original source notices remain in the files.
