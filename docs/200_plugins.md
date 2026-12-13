# Plugins

Pipelines are composed of plugins: each one adds a step type—building,
testing, linting, documenting, packaging or deploying. Every plugin page
documents its configuration fields, default values and examples.

| Plugin                             | Description                                                 |
| ---------------------------------- | ----------------------------------------------------------- |
| [bash](plugins/210_plugin_bash.md)         | Run shell commands in a container — e.g., packaging build artifacts. |
| [skip](plugins/211_plugin_skip.md)         | Disable a step intentionally, keeping the pipeline structure intact. |
| [fetch](plugins/212_plugin_fetch.md)       | Fetch deps from URLs, GitHub, internal Git servers, or local files. |
| [git_deploy](plugins/220_plugin_git_deploy.md) | Export only production files from a repo to a deploy directory. |
| [git_publish](plugins/221_plugin_git_publish.md) | Copy generated files to another Git repo — e.g., publishing a docs site. |
| [mkdocs_material](plugins/230_plugin_mkdocs_material.md) | Build a documentation site with MkDocs Material. |
| [mkdocs_material config](plugins/231_plugin_mkdocs_material_config.md) | Generate the configuration used by the documentation site build. |
| [pandoc](plugins/232_plugin_pandoc.md)     | Convert Markdown to PDF/HTML — e.g., README to a release PDF. |
| [beamer](plugins/233_plugin_beamer.md)     | Render Markdown slides as a LaTeX Beamer PDF presentation. |
| [plantuml](plugins/234_plugin_plantuml.md) | Render PlantUML diagrams to SVG/PNG. |
| [pikchr](plugins/235_plugin_pikchr.md)     | Render Pikchr diagrams to SVG from compact source. |
| [docmd](plugins/236_plugin_docmd.md)       | Generate Markdown documentation extracted from source files. |
| [doxygen](plugins/237_plugin_doxygen.md)   | Generate API documentation from C/C++ sources with Doxygen. |
| [asciidoc](plugins/238_plugin_asciidoc.md) | Convert AsciiDoc sources to HTML or PDF. |
| [clang-format](plugins/240_plugin_clang-format.md) | Reformat C/C++ code to a consistent style. |
| [clang-format config](plugins/241_plugin_clang-format_config.md) | Create and verify a C/C++ code style configuration. |
| [cpp](plugins/241_plugin_cpp.md)           | Compile and link C/C++ projects (GCC/Clang images). |
| [clang-tidy](plugins/242_plugin_clang-tidy.md) | Lint and statically check C/C++ code with clang-tidy. |
| [cppcheck](plugins/243_plugin_cppcheck.md) | Static analysis for C/C++ — find bugs and unsafe patterns. |
| [flawfinder](plugins/244_plugin_flawfinder.md) | Scan C/C++ sources for known security weaknesses. |
| [jfrog](plugins/250_plugin_jfrog.md)       | Upload/download artifacts to/from JFrog Artifactory. |
| [minio](plugins/251_plugin_minio.md)       | Store artifacts in MinIO or any S3-compatible bucket. |
| [npm](plugins/252_plugin_npm.md)           | Node.js pipelines: install, build, test and publish packages. |
| [raspberry_pico](plugins/253_plugin_raspberry_pico.md) | Build Raspberry Pi Pico firmware with the pico SDK. |
| [cpp compiler image](plugins/254_plugin_cpp_compiler.md) | C/C++ build image: GCC, Clang, CMake, ARM toolchains. |
| [mermaid](plugins/255_plugin_mermaid.md)   | Render mermaid diagrams from Markdown to SVG/PNG. |
| [docker_build](plugins/256_plugin_docker_build.md) | Build container images from a Dockerfile. |
| [vhdl-format](plugins/257_plugin_vhdl-format.md) | Format VHDL sources with GHDL. |
| [template](plugins/258_plugin_template.md) | Render output files from Tera templates — e.g., configs. |
| [poppler](plugins/259_plugin_poppler.md)   | Convert PDF pages to images — e.g., page previews. |
| [golang](plugins/260_plugin_golang.md)     | Go pipelines: build, test, vet and format code. |
| [default docker images](plugins/261_plugin_default_docker_images.md) | Reference: default container image per plugin. |
| [unsafe](plugins/299_plugin_unsafe.md)     | Run shell commands directly on the host — no container. |