# split common config from {1}
# no-exec, only use with source

case "${1}" in
     "v3" | "v3_wireless")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="v3_wireless"
          ;;
     "v3_wired")
          # the layout that I do it. V3
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="v3_wired"
          ;;
     "legacy_v2" | "v2_wired")     # no v2 flag
          # the layout that I do it. V2
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="v2"
          ;;

     ## dafault map for test
     "wlvr" | "vrwl")
          # WireLess Voyager Reference
          # Voyager Reference WireLess
          declare -r vendor="zsa"
          declare -r product="wireless_voyager"
          declare -r keymap="5LXY6"
          ;;
     "vr")
          # Voyager Reference
          declare -r vendor="zsa"
          declare -r product="voyager"
          declare -r keymap="eL7zm"
          ;;
     *)
          # no hit error exit
          echo "no hit spec arg, exit, see __conf_case.sh"
          echo ""
          exit 1
          ;;
esac
