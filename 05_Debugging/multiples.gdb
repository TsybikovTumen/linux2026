set pagination off
file ./range
break range_get if r->current % 5 == 0
commands
    silent
    printf "@@@ start=%d stop=%d step=%d current=%lld\n", r->start, r->stop, r->step, r->current
    continue
end
run 1 12 > /dev/null
if $_exitcode != 0
    quit 1
end
