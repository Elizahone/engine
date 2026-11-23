{
  description = "Hazel engine development environment";

  inputs = {
    nixpkgs.url = "https://mirrors.ustc.edu.cn/nix-channels/nixos-26.05/nixexprs.tar.xz";
  };

  outputs = { self, nixpkgs, ... }:
    let
      system = "x86_64-linux";
    in {
      devShells.${system}.default = let
        pkgs = import nixpkgs { inherit system; };
      in pkgs.mkShell {
        packages = with pkgs; [
          cmake
          glfw
          clang-tools
        ];

        shellHook = ''
          exec zsh
          echo "Welcome to the Hazel shell"
        '';
      };
    };
}
