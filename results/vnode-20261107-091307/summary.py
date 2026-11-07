import json,sys,statistics as st,collections
rs=[json.loads(l) for l in open(sys.argv[1]+'/runs.jsonl')]
g=collections.defaultdict(list)
for r in rs: g[(r['a_threads'],r['cfg'])].append(r)
print("| A потоков | B | A, мс (медиана; повторы) | A, ГБ/с | B, мс | B, мкс на диапазон | B, ГБ | B кончились |")
print("|---|---|---|---|---|---|---|---|")
for (at,c),v in g.items():
    m=lambda k: st.median(x[k] for x in v)
    print(f"| {at} | `{c}` | {m('a_ms'):.0f} ({', '.join('%.0f'%x['a_ms'] for x in v)}) | {m('a_gbps'):.3f} | {m('b_ms'):.0f} | {m('b_call_us'):.1f} | {m('b_gb'):.2f} | {sum(x['b_ran_out'] for x in v)} |")
