set pagination off
file ./range
set $n = 0
break range.c:26
commands
    silent
    set $n = $n + 1
    if $n >= 28 && $n <= 35
        printf "@@@ n=%d start=%d stop=%d step=%d current=%lld\n", $n, start, stop, step, i
    end
    continue
end
run -100 100 3 > /dev/null
if $_exitcode != 0
    quit 1
end
