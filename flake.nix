{
  description = "microCI — Write your pipeline once. Run it anywhere.";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = nixpkgs.lib.genAttrs systems;
    in {
      packages = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          runtimeDeps = with pkgs; [
            jq
            yq-go
            curl
            openssh
            docker
          ];
        in {
          default = pkgs.stdenv.mkDerivation {
            pname = "microci";
            version = let
              versionText = builtins.replaceStrings [ "\n" ] [ " " ]
                (builtins.readFile ./include/MicroCI.hpp);
            in builtins.elemAt
              (builtins.match ''.*microCI_version "([0-9.]+)".*'' versionText)
              0;
            src = ./.;

            nativeBuildInputs = with pkgs; [
              gnumake
              makeWrapper
              xxd
              yq-go
            ];

            buildInputs = with pkgs; [
              spdlog
              fmt
              yaml-cpp
              cryptopp
              openssl
              zstd
              zlib
            ];

            # The source tree already contains the pinned, vendored headers in
            # include/3rd.  Do not fetch or replace them during the build: Nix
            # builds run without network access and the committed copies are
            # the source of truth for this project.
            dontConfigure = true;

            buildPhase = ''
              runHook preBuild
              make -C src all USE_BIN_COMPRESSION=0 USE_STATIC_LINKING=0
              runHook postBuild
            '';

            doCheck = true;
            checkPhase = ''
              runHook preCheck
              bin/microCI --version
              runHook postCheck
            '';

            installPhase = ''
              runHook preInstall
              install -Dm755 bin/microCI $out/bin/microCI
              wrapProgram $out/bin/microCI \
                --prefix PATH : ${pkgs.lib.makeBinPath runtimeDeps}
              runHook postInstall
            '';

            meta = with pkgs.lib; {
              description = "Generate portable, auditable CI bash scripts from YAML";
              homepage = "https://microci.dev";
              license = licenses.mit;
              maintainers = [
                {
                  github = "geraldolsribeiro";
                  name = "Geraldo Luis da Silva Ribeiro";
                }
              ];
              mainProgram = "microCI";
              platforms = platforms.linux;
            };
          };
        });

      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in {
          default = pkgs.mkShell {
            packages = with pkgs; [
              clang-tools
              cppcheck
              flawfinder
              gdb
              gnumake
              xxd
              yq-go
              jq
              curl
              openssh
              docker
              spdlog
              fmt
              yaml-cpp
              cryptopp
              openssl
              zstd
              zlib
            ];
          };
        });
    };
}
