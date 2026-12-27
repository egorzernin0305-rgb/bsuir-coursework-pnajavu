import zipfile, xml.etree.ElementTree as ET, pymupdf
NS="http://schemas.microsoft.com/office/visio/2012/main"
MM=72/25.4
OUT="Схемы/Схема_алгоритма_ПД3_исправленная.vsdx"
z=zipfile.ZipFile(OUT); root=ET.fromstring(z.read("visio/pages/page1.xml"))
page=pymupdf.open(); pg=page.new_page(width=420*MM,height=297*MM)
bg=pymupdf.open("Схемы/Схема_алгоритма_ПД3 (1).pdf")
pg.show_pdf_page(pg.rect,bg,0)
pg.draw_rect(pymupdf.Rect(33.5*MM,30.5*MM,412*MM,233*MM),color=None,fill=(1,1,1))
pg.draw_rect(pymupdf.Rect(296*MM,253*MM,366*MM,281*MM),color=None,fill=(1,1,1))
pg.insert_font(fontname="gost",fontfile="trebovania-main/Копия GOST_B_0.ttf")
font=pymupdf.Font(fontfile="trebovania-main/Копия GOST_B_0.ttf")
def cells(s): return {e.get('N'):e.get('V') for e in s.findall(f"{{{NS}}}Cell")}
for s in root.find(f"{{{NS}}}Shapes"):
    if int(s.get('ID'))<2001: continue
    c=cells(s)
    px,py,w,h=(float(c['PinX']),float(c['PinY']),float(c['Width']),float(c['Height']))
    X0=(px-w/2)*25.4; Y0=297-(py+h/2)*25.4
    f=lambda lx: (X0+lx*25.4)*MM
    g=lambda ly: (Y0+(h-ly)*25.4)*MM
    lw=float(c.get('LineWeight','0.011'))*72
    fillpat=c.get('FillPattern','0')
    for sec in s.findall(f"{{{NS}}}Section"):
        if sec.get('N')!='Geometry': continue
        gc={e.get('N'):e.get('V') for e in sec.findall(f"{{{NS}}}Cell")}
        pts=[({e.get('N'):float(e.get('V')) for e in r.findall(f"{{{NS}}}Cell")}) for r in sec.findall(f"{{{NS}}}Row")]
        if not pts: continue
        col=None if gc.get('NoLine')=='1' else (0,0,0)
        fill=(0,0,0) if (gc.get('NoFill')=='0' and fillpat=='1') else None
        sp=pg.new_shape()
        if float(c.get('Rounding','0'))>=0.49 and len(pts)==4:
            sp.draw_rect(pymupdf.Rect(f(0),g(h),f(w),g(0)),radius=0.5)
        else:
            pp=[pymupdf.Point(f(p['X']),g(p['Y'])) for p in pts]
            sp.draw_polyline(pp+[pp[0]])
        sp.finish(color=col,fill=fill,width=(lw if lw>0.05 else 0.05),closePath=True); sp.commit()
    t=s.find(f"{{{NS}}}Text")
    if t is None: continue
    text="".join(t.itertext()); size=3.2
    for sec in s.findall(f"{{{NS}}}Section"):
        if sec.get('N')=='Character':
            for r in sec.findall(f"{{{NS}}}Row"):
                for e in r.findall(f"{{{NS}}}Cell"):
                    if e.get('N')=='Size': size=float(e.get('V'))*25.4
    lines=text.split("\n"); step=size*1.5
    cx=(px)*25.4; cy=297-py*25.4
    y_first=cy-(len(lines)-1)*step/2+size*0.36
    for i,l in enumerate(lines):
        wl=font.text_length(l,fontsize=size*MM)/MM
        pg.insert_text(pymupdf.Point((cx-wl/2)*MM,(y_first+i*step)*MM),l,fontname="gost",fontsize=size*MM,color=(0,0,0))
page.save("/tmp/preview/vsdx_render.pdf")
pg.get_pixmap(dpi=130).save("/tmp/preview/vsdx_render.png")
print("ok")
