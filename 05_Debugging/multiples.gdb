set pagination off
file ./range
break range.c:26 if i % 5 == 0
commands
    silent
    printf "@@@ start=%d stop=%d step=%d current=%lld\n", start, stop, step, i
    continue
end
run 1 12 > /dev/null
if $_exitcode != 0
    quit 1
end
