# Plugins

Pipelines are composed of plugins: each one adds a step type—building,
testing, linting, documenting, packaging or deploying. Every plugin page
documents its configuration fields, default values and examples.

| Plugin                             | Description                                                 |
| ---------------------------------- | ----------------------------------------------------------- |
| [bash](210_plugin_bash.md)         | Run shell commands in a container — e.g., packaging build artifacts. |
| [skip](211_plugin_skip.md)         | Disable a step intentionally, keeping the pipeline structure intact. |
| [fetch](212_plugin_fetch.md)       | Fetch deps from URLs, GitHub, internal Git servers, or local files. |
| [git_deploy](220_plugin_git_deploy.md) | Export only production files from a repo to a deploy directory. |
| [git_publish](221_plugin_git_publish.md) | Copy generated files to another Git repo — e.g., publishing a docs site. |
| [mkdocs_material](230_plugin_mkdocs_material.md) | Build a documentation site with MkDocs Material. |
| [mkdocs_material config](231_plugin_mkdocs_material_config.md) | Generate the configuration used by the documentation site build. |
| [pandoc](232_plugin_pandoc.md)     | Convert Markdown to PDF/HTML — e.g., README to a release PDF. |
| [beamer](233_plugin_beamer.md)     | Render Markdown slides as a LaTeX Beamer PDF presentation. |
| [plantuml](234_plugin_plantuml.md) | Render PlantUML diagrams to SVG/PNG. |
| [pikchr](235_plugin_pikchr.md)     | Render Pikchr diagrams to SVG from compact source. |
| [docmd](236_plugin_docmd.md)       | Generate Markdown documentation extracted from source files. |
| [doxygen](237_plugin_doxygen.md)   | Generate API documentation from C/C++ sources with Doxygen. |
| [asciidoc](238_plugin_asciidoc.md) | Convert AsciiDoc sources to HTML or PDF. |
| [clang-format](240_plugin_clang-format.md) | Reformat C/C++ code to a consistent style. |
| [clang-format config](241_plugin_clang-format_config.md) | Create and verify a C/C++ code style configuration. |
| [cpp](241_plugin_cpp.md)           | Compile and link C/C++ projects (GCC/Clang images). |
| [clang-tidy](242_plugin_clang-tidy.md) | Lint and statically check C/C++ code with clang-tidy. |
| [cppcheck](243_plugin_cppcheck.md) | Static analysis for C/C++ — find bugs and unsafe patterns. |
| [flawfinder](244_plugin_flawfinder.md) | Scan C/C++ sources for known security weaknesses. |
| [jfrog](250_plugin_jfrog.md)       | Upload/download artifacts to/from JFrog Artifactory. |
| [minio](251_plugin_minio.md)       | Store artifacts in MinIO or any S3-compatible bucket. |
| [npm](252_plugin_npm.md)           | Node.js pipelines: install, build, test and publish packages. |
| [raspberry_pico](253_plugin_raspberry_pico.md) | Build Raspberry Pi Pico firmware with the pico SDK. |
| [cpp compiler image](254_plugin_cpp_compiler.md) | C/C++ build image: GCC, Clang, CMake, ARM toolchains. |
| [mermaid](255_plugin_mermaid.md)   | Render mermaid diagrams from Markdown to SVG/PNG. |
| [docker_build](256_plugin_docker_build.md) | Build container images from a Dockerfile. |
| [vhdl-format](257_plugin_vhdl-format.md) | Format VHDL sources with GHDL. |
| [template](258_plugin_template.md) | Render output files from Tera templates — e.g., configs. |
| [poppler](259_plugin_poppler.md)   | Convert PDF pages to images — e.g., page previews. |
| [golang](260_plugin_golang.md)     | Go pipelines: build, test, vet and format code. |
| [nodejs](262_plugin_nodejs.md)     | Node.js pipelines with npm, npx, TypeScript, React and Vue.js. |
| [default docker images](261_plugin_default_docker_images.md) | Reference: default container image per plugin. |
| [unsafe](299_plugin_unsafe.md)     | Run shell commands directly on the host — no container. |