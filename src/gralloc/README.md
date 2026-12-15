# Source-only gralloc wrapper

The three source files implement project-specific UMP import bookkeeping and the wrapper described in the historical A4 report. Existing A13 licence inventory attributed the shim to the project owner; owner approval in R2 applies Apache-2.0 to this independent source. Publication attribution: vyslsrn. A licence header was added to these publication copies only.

No stock gralloc, Mali library or firmware is included. The wrapper expects the owner's compatible stock gralloc module through DT_NEEDED as gralloc.mehmet_stock.so and Android gralloc/log headers. Source includes documented legacy private-handle ABI fields; it does not distribute the proprietary library. No standalone build is provided or performed. Exact linker/toolchain integration and broader device licensing remain outside this partial source release. Do not replace system libraries from this review package without a separately reviewed installation process.
