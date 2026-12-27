import zipfile, math
import xml.etree.ElementTree as ET

SRC="Схемы/Схема_алгоритма_ПД3.vsdx"
OUT="Схемы/Схема_алгоритма_ПД3_исправленная.vsdx"
NS="http://schemas.microsoft.com/office/visio/2012/main"
ET.register_namespace('',NS)
ET.register_namespace('r','http://schemas.openxmlformats.org/officeDocument/2006/relationships')
MMI=1/25.4; FONT="GOST type B"
z=zipfile.ZipFile(SRC)
root=ET.fromstring(z.read("visio/pages/page1.xml"))
shapes=root.find(f"{{{NS}}}Shapes")

def cellv(s,n):
    c=s.find(f"{{{NS}}}Cell[@N='{n}']")
    try: return float(c.get('V'))
    except (TypeError,ValueError): return None
def textof(s):
    t=s.find(f"{{{NS}}}Text")
    return "".join(t.itertext()).strip() if t is not None else ""

def inside_diagram(s):
    x,y=cellv(s,'PinX'),cellv(s,'PinY')
    return x is not None and y is not None and 1.32<=x<=16.22 and 2.52<=y<=10.50
n=0
for s in list(shapes):
    if inside_diagram(s): shapes.remove(s); n+=1
print("removed:",n,"kept:",len(shapes))

OLD_TITLE={"Схема алгоритма отмены","последнего действия","CommandManager::undo"}
for sh in list(shapes):
    if textof(sh) in OLD_TITLE: shapes.remove(sh)

_sid=[2000]
def base(w,h,cx,cy):
    _sid[0]+=1
    s=ET.SubElement(shapes,f"{{{NS}}}Shape")
    s.set('ID',str(_sid[0])); s.set('Type','Shape')
    s.set('LineStyle','1'); s.set('FillStyle','1'); s.set('TextStyle','3')
    def c(nm,v,u=None):
        e=ET.SubElement(s,f"{{{NS}}}Cell"); e.set('N',nm); e.set('V',str(v))
        if u: e.set('U',u)
    c('PinX',round(cx*MMI,6)); c('PinY',round((297-cy)*MMI,6))
    c('Width',round(w*MMI,6)); c('Height',round(h*MMI,6))
    c('LocPinX',round(w*MMI/2,6)); c('LocPinY',round(h*MMI/2,6))
    c('Angle',0); c('FlipX',0); c('FlipY',0); c('ResizeMode',0)
    c('LineWeight',round(0.4*MMI,6)); c('LineColor','#000000')
    c('FillForegnd','#FFFFFF'); c('FillPattern',0)
    c('Rounding',0)
    c('VerticalAlign',1); c('HorzAlign',1)
    c('TopMargin',0,'PT'); c('BottomMargin',0,'PT'); c('LeftMargin',0,'PT'); c('RightMargin',0,'PT')
    return s

def setc(s,name,val):
    for e in s.findall(f"{{{NS}}}Cell"):
        if e.get('N')==name: e.set('V',str(val)); return
    e=ET.SubElement(s,f"{{{NS}}}Cell"); e.set('N',name); e.set('V',str(val))

def add_text(s,txt,size):
    t=ET.SubElement(s,f"{{{NS}}}Text"); t.text=txt
    sec=ET.SubElement(s,f"{{{NS}}}Section"); sec.set('N','Character')
    row=ET.SubElement(sec,f"{{{NS}}}Row"); row.set('IX','0')
    for nm,v in [('Font',FONT),('Style','34'),('Size',round(size*MMI,6)),('LangID','ru-RU')]:
        e=ET.SubElement(row,f"{{{NS}}}Cell"); e.set('N',nm); e.set('V',str(v))

def add_geom(s,pts,closed=True,no_fill=1,ix=0):
    g=ET.SubElement(s,f"{{{NS}}}Section"); g.set('N','Geometry'); g.set('IX',str(ix))
    for nm,v in [('NoFill',no_fill),('NoLine',0),('NoShow',0),('NoSnap',0),('NoQuickDrag',0)]:
        e=ET.SubElement(g,f"{{{NS}}}Cell"); e.set('N',nm); e.set('V',str(v))
    seq=pts+([pts[0]] if closed else [])
    for i,(x,y) in enumerate(seq):
        row=ET.SubElement(g,f"{{{NS}}}Row"); row.set('T','MoveTo' if i==0 else 'LineTo'); row.set('IX',str(i+1))
        for nm,v in [('X',round(x*MMI,6)),('Y',round(y*MMI,6))]:
            e=ET.SubElement(row,f"{{{NS}}}Cell"); e.set('N',nm); e.set('V',str(v))

# ---------- символы (локальные координаты, Y вверх) ----------
def terminator(x,y,w,h,lines,size):          # начало/конец: скруглённый прямоугольник
    s=base(w,h,x+w/2,y+h/2); setc(s,'Rounding',0.5)
    add_geom(s,[(0,0),(w,0),(w,h),(0,h)]); add_text(s,lines,size); return s
def process(x,y,w,h,lines,size,sub=False):
    s=base(w,h,x+w/2,y+h/2)
    add_geom(s,[(0,0),(w,0),(w,h),(0,h)]); add_text(s,lines,size)
    if sub:
        for k,bx in enumerate((2.5,w-2.5)): add_geom(s,[(bx,0),(bx,h)],closed=False,ix=k+1)
    return s
def data(x,y,w,h,lines,size,sl=6.0):
    s=base(w,h,x+w/2,y+h/2)
    add_geom(s,[(sl,0),(w,0),(w-sl,h),(0,h)]); add_text(s,lines,size); return s
def decision(cx,cy,w,h,lines,size):
    s=base(w,h,cx,cy)
    add_geom(s,[(w/2,0),(w,h/2),(w/2,h),(0,h/2)]); add_text(s,lines,size); return s
def connector(x1,y1,x2,y2):
    w=max(abs(x2-x1),0.01); h=max(abs(y2-y1),0.01)
    s=base(w,h,(x1+x2)/2,(y1+y2)/2); setc(s,'LineWeight',round(0.4*MMI,6))
    add_geom(s,[(x1-(x1+x2)/2+w/2,y1-(y1+y2)/2+h/2),(x2-(x1+x2)/2+w/2,y2-(y1+y2)/2+h/2)],closed=False)
    return s
def arrowhead(x,y,dx,dy,L=2.6,W=0.95):
    d=math.hypot(dx,dy); ux,uy=dx/d,dy/d
    p1=(x-L*ux+W*uy,y-L*uy-W*ux); p3=(x-L*ux-W*uy,y-L*uy+W*ux)
    xs=[p1[0],x,p3[0]]; ys=[p1[1],x*0+y,p3[1]]
    minx,maxx,miny,maxy=min(xs),max(xs),min(ys),max(ys)
    w=max(maxx-minx,.1); h=max(maxy-miny,.1)
    s=base(w,h,(minx+maxx)/2,(miny+maxy)/2); setc(s,'LineWeight',0)
    add_geom(s,[(p[0]-minx,p[1]-miny) for p in (p1,(x,y),p3)],no_fill=0); setc(s,'FillForegnd','#000000'); return s
def label(cx,cy,txt,size=2.5,fill=None):
    w=len(txt)*size*0.65+1.0; h=size*1.6
    s=base(w,h,cx,cy); setc(s,'LineWeight',0)
    if fill: setc(s,'FillPattern',1); setc(s,'FillForegnd',fill)
    add_text(s,txt,size); return s
def note(x,y,txt,size=2.9):
    lines=txt.split("\n"); w=max(len(l) for l in lines)*size*0.62+2
    h=len(lines)*size*1.5+1
    s=base(w,h,x+w/2,y+h/2); setc(s,'LineWeight',0)
    add_text(s,txt,size); return s

CX=142
terminator(CX-27,38,54,14,"Начало",3.5);  label(CX-25.5,35.6,"A04")
connector(CX,52,CX,62)
data(CX-56,62,112,22,"Вх.: history_ — стек выполненных команд\nПр.: —\nВых.: —",3.1); label(CX-54.5,59.6,"B04")
connector(CX,84,CX,94)
decision(CX,106,68,24,"Стек пуст?\nhistory_.empty()",3.2); label(CX-31.5,97.6,"D04")
connector(CX-34,106,CX-46,106); arrowhead(CX-46,106,-1,0)
terminator(36,99,60,14,"Исключение\nNotFoundException",2.9); label(37.5,96.6,"D02")
label(CX-40,102.4,"Да",3.0)
connector(CX,118,CX,128); label(CX+3.2,124,"Нет",3.0)
process(CX-56,128,112,16,"ф. Stack::at(1)\nДоступ к команде с вершины стека",3.2,True); label(CX-54.5,125.6,"F04")
connector(CX,144,CX,154)
process(CX-64,154,128,22,"ф. Command::undo()\nОтмена команды, находящейся на\nвершине стека: history_.at(1)->undo()",3.2,True); label(CX-62.5,151.6,"H04")
connector(CX,176,CX,186)
process(CX-56,186,112,18,"ф. Stack::remove(1)\nУдаление команды из стека\nпосле успешной отмены",3.2,True); label(CX-54.5,183.6,"K04")
connector(CX,204,CX,214)
terminator(CX-27,214,54,14,"Конец",3.5); label(CX-25.5,211.6,"L04")
for (x1,y1,x2,y2) in [(CX,52,CX,62),(CX,84,CX,94),(CX,118,CX,128),(CX,144,CX,154),(CX,176,CX,186),(CX,204,CX,214)]:
    arrowhead(x2,y2,x2-x1,y2-y1)

NX=252
def lead(x1,y1,x2):
    for c_ in (connector(x1,y1,x2,y1), connector(x2,y1,x2,y1-3.0)): setc(c_,'LineWeight',round(0.3*MMI,6))
note(NX,64,"history_ — Stack<std::unique_ptr<Command>>\n(контейнер из Stack.h, позиция 1 —\nвершина стека). В стеке хранятся\nкоманды, уже выполненные над базой\nданных; каждая команда умеет себя\nотменять (полиморфный undo()).")
lead(CX+57,72,NX-2.5)
note(NX,102,"Если стек пуст, отменять нечего:\nметод выбрасывает исключение\nNotFoundException (Exceptions.h)\nи завершается.")
lead(CX+35,106,NX-2.5)
note(NX,130,"at(1) возвращает ссылку на элемент\nс вершины стека (позиция 1);\nкоманда из стека не извлекается.")
lead(CX+57,136,NX-2.5)
note(NX,160,"Вызывается виртуальный undo() команды.\nДля ApplyOrderCommand::undo() это\norder_->revert(db) — возврат прежних\nданных — и затем PersonnelDatabase::\nremoveLastOrder() — удаление последней\nзаписи журнала.")
lead(CX+65,168,NX-2.5)
note(NX,196,"Если undo() выбросил исключение,\nremove(1) не выполняется: команда\nостаётся в стеке и целостность\nистории команд не нарушается.")
lead(CX+57,196,NX-2.5)
def cnote(cx,y,t,size=3.4):
    w=len(t)*size*0.62+2
    note(cx-w/2,y,t,size)
cnote(331,255.5,"Отмена последнего действия")
cnote(331,260.0,"Схема алгоритма")
cnote(331,264.5,"CommandManager::undo")
note(36,247,"Метод CommandManager::undo() отменяет последнее выполненное действие.\nКоманда извлекается с вершины стека history_ и отменяется полиморфным\nвызовом undo(), после чего элемент стека удаляется методом remove(1).\nУдаление выполняется отдельным шагом, поэтому исключение в undo()\nне нарушает целостность истории: команда остаётся в стеке и отмена\nможет быть повторена.",2.8)
connector(34,240.5,34,267.5)

xml=ET.tostring(root,encoding='utf-8',xml_declaration=True)
with zipfile.ZipFile(OUT,'w',zipfile.ZIP_DEFLATED) as out:
    for it in z.infolist():
        out.writestr(it, xml if it.filename=="visio/pages/page1.xml" else z.read(it.filename))
print("ok",OUT,len(shapes),"shapes")
