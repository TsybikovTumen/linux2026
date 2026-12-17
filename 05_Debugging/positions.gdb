set pagination off
file ./range
set $n = 0
break range_get
commands
    silent
    set $n = $n + 1
    if $n >= 28 && $n <= 35
        printf "@@@ n=%d start=%d stop=%d step=%d current=%lld\n", $n, r->start, r->stop, r->step, r->current
    end
    continue
end
run -100 100 3 > /dev/null
if $_exitcode != 0
    quit 1
end
