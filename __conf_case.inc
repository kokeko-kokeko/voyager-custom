# split common config from {1}
# no-exec, only use with source

case "${1}" in
     # use symlink alias for easy read
     "v3" | "v3_wireless" | "v3-wireless" | "wireless")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="v3_wireless"
          ;;
     "v3_wired" | "v3-wired" | "wired")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="v3_wired"
          ;;

     "wlvr" | "vrwl" | "wireless_voyager_reference" | "wireless-voyager-reference")
          # WireLess Voyager Reference
          # Voyager Reference WireLess
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="wireless_voyager_reference"
          ;;
     *)
          # no hit error exit
          echo "no hit spec arg, fallback default, v3 wireless"
          echo ""
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="v3_wireless"
          #exit 1
          ;;
esac
