"""Joins the files of lv_font_conv into one header: see theme_font.sh."""
import re,sys
out='/* Barlow, SIL Open Font License 1.1 (packaging/BARLOW-OFL.txt). Generated with lv_font_conv 1.5: tools/theme_font.sh */\n'
for n in (18,22,30,46,52,78,124):
    s=open(f'{sys.argv[1]}/fb{n}.c').read()
    i=s.index('/*-----------------\n *    BITMAPS'); s=s[i:]
    s=s[:s.rindex('#endif')]
    s=re.sub(r'(?<!\.)\b(glyph_bitmap|glyph_dsc|cmaps|font_dsc|cache|unicode_list_\d+|glyph_id_ofs_list_\d+|kern_pair_\w+|kern_pairs|kern_left_class_mapping|kern_right_class_mapping|kern_class_values|kern_classes)\b',lambda m:f'th{n}_{m[1]}',s)
    s=s.replace(f'fb{n}',f'th_font_{n}').replace('const lv_font_t th_font','static const lv_font_t th_font').replace('static static','static')
    s=re.sub(r'\n(\s*)/\* U\+.*?\*/',lambda m:'\n'+m[1]+m[0].strip(),s)
    if n==30:s=s.replace('.line_height = 35,','.line_height = 34,') # a tilde on a capital, and nothing else, would take the 35th
    out+=s
open(sys.argv[2],'w').write(out)
