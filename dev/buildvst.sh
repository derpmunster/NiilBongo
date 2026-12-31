# Steinberg's VST3 objects for niilbongo/dev-build.sh, into /tmp/vo
cd "$(dirname "$0")/.." || exit; ROOT=$PWD
S=third_party/vst3sdk; mkdir -p /tmp/vo
Z="python3 -m ziglang c++ -target x86_64-windows-gnu -std=c++17 -O2 -DRELEASE=1 -DNDEBUG -I$S -w"
SRC="base/source/baseiids base/source/fbuffer base/source/fdebug base/source/fobject base/source/fstreamer base/source/fstring base/source/updatehandler base/thread/source/flock pluginterfaces/base/conststringtable pluginterfaces/base/coreiids pluginterfaces/base/funknown pluginterfaces/base/ustring public.sdk/source/common/commoniids public.sdk/source/common/pluginview public.sdk/source/main/dllmain public.sdk/source/main/pluginfactory public.sdk/source/main/moduleinit public.sdk/source/vst/vstsinglecomponenteffect public.sdk/source/vst/vstcomponentbase public.sdk/source/vst/vstbus public.sdk/source/vst/vstinitiids public.sdk/source/vst/vstparameters"
O=""; for f in $SRC; do o=/tmp/vo/$(basename $f).o; [ $o -nt $S/$f.cpp ] || $Z -c $S/$f.cpp -o $o 2>&1 | grep error; O="$O $o"; done
