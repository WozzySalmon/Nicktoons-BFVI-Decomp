import json,sys
r=json.load(open('build/GU6E78/report.json'))
for u in r['units']:
    if any(a in u['name'] for a in sys.argv[1:]):
        print(u['name'],u['measures'].get('matched_code_percent'),u['measures'].get('matched_data_percent'),[ (s['name'],s.get('fuzzy_match_percent')) for s in u.get('sections',[])])
        for f in u.get('functions',[]):
            if f.get('fuzzy_match_percent',0)<100: print('  ',f['name'],f['size'],f.get('fuzzy_match_percent'))
