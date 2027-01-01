#!/bin/sh
# Optional. Rebuild the 512 x 128 straight-alpha PowerVR logo from its paths.
set -eu
p=$(mktemp -d)
trap 'rm -rf "$p"' EXIT
inkscape tools/title.svg -w 2048 -o "$p/mark.png"
magick "$p/mark.png" -resize 512x128 -depth 8 rgba:- | perl -0777 -ne '
  @v=unpack("C*",$_);
  for($i=0;$i<@v;$i+=4){
    ($r,$g,$b,$a)=@v[$i..$i+3];
    print pack("v",(($a>>4)<<12)|(($r>>4)<<8)|(($g>>4)<<4)|($b>>4));
  }' > assets/title.argb
test "$(wc -c <assets/title.argb)" -eq 131072
