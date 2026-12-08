# split common config from {1}
# no-exec, only use with source

case "${1}" in
     # use symlink alias for easy read
     "v3" | "v3_wireless" | "v3-wireless")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="v3_wireless"
          ;;
     "v3_wired" | "v3-wired")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="v3_wired"
          ;;
     "legacy_v2" | "legacy-v2" | "v2_wired" | "v2-wired")     # no v2 flag
          # the layout that I do it. V2
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="v2"
          ;;

     "wlvr" | "vrwl" | "wireless_voyager_reference" | "wireless-voyager-reference")
          # WireLess Voyager Reference
          # Voyager Reference WireLess
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="wireless_voyager_reference"
          ;;
     "vr" | "voyager_reference" | "voyager-reference")
          # Voyager Reference
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="voyager_reference"
          ;;
     *)
          # no hit error exit
          echo "no hit spec arg, exit, see __conf_case.sh"
          echo ""
          exit 1
          ;;
esac
