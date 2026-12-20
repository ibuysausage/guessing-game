{
  description = "Raylib development environment";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = {
    self,
    nixpkgs,
    ...
  }: let
    system = "x86_64-linux";
  in {
    devShells."${system}".default = let
      pkgs = import nixpkgs {
        inherit system;
      };
    in
      pkgs.mkShell {
        packages = [
          pkgs.gcc
          pkgs.gnumake
          pkgs.bear
          pkgs.pkg-config
        ];
        nativeBuildInputs = [pkgs.raylib];
        buildInputs = [pkgs.raylib];

        # Audio dependencies
        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [pkgs.alsa-lib];

        shellHook = ''
          bear -- make
        '';
      };
  };
}
