cd @WORK@/sig; S=@REPO@; @FLEDGE@ build --release --lib static $S/engine/fledge/try_signals.fdg -o try.a 2>&1 | cut -c1-300; ls
