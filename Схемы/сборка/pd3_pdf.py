import pymupdf, math
MM=72/25.4
SRC="Схемы/Схема_алгоритма_ПД3 (1).pdf"
OUT="Схемы/Схема_алгоритма_ПД3_исправленная.pdf"
FP="trebovania-main/Копия GOST_B_0.ttf"
font=pymupdf.Font(fontfile=FP)
bg=pymupdf.open(SRC)
doc=pymupdf.open(); page=doc.new_page(width=420*MM,height=297*MM)
page.show_pdf_page(page.rect,bg,0)
page.draw_rect(pymupdf.Rect(33.5*MM,30.5*MM,412*MM,233*MM),color=None,fill=(1,1,1))
# rewrite title cell of the stamp (графа 1: наименование изделия + документа)
page.draw_rect(pymupdf.Rect(296*MM,253*MM,366*MM,281*MM),color=None,fill=(1,1,1))
page.insert_font(fontname="gost",fontfile=FP)
def P(x,y):return pymupdf.Point(x*MM,y*MM)
def line(x1,y1,x2,y2,w=0.4):page.draw_line(P(x1,y1),P(x2,y2),color=(0,0,0),width=w*MM,lineCap=0)
def poly(pts,w=0.4,close=False):
    seq=pts+([pts[0]] if close else [])
    for a,b in zip(seq,seq[1:]):line(a[0],a[1],b[0],b[1],w)
def tw(s,size):return font.text_length(s,fontsize=size*MM)/MM
def txt(x,y,s,size=3.5,align="left"):
    if align=="center":x-=tw(s,size)/2
    if align=="right":x-=tw(s,size)
    page.insert_text(P(x,y),s,fontname="gost",fontsize=size*MM,color=(0,0,0))
def rows(x,y,lines,size=3.0,step=None):
    step=step or size*1.5
    for i,s in enumerate(lines):txt(x,y+i*step,s,size)
def arrow(pts,w=0.4):
    poly(pts,w)
    (x0,y0),(x1,y1)=pts[-2],pts[-1]
    d=math.hypot(x1-x0,y1-y0);ux,uy=(x1-x0)/d,(y1-y0)/d;L,W=2.6,0.95
    poly([(x1-L*ux+W*uy,y1-L*uy-W*ux),(x1,y1),(x1-L*ux-W*uy,y1-L*uy+W*ux)],w)
def rect(x,y,w,h,lw=0.4):page.draw_rect(pymupdf.Rect(x*MM,y*MM,(x+w)*MM,(y+h)*MM),color=(0,0,0),width=lw*MM)
def capsule(x,y,w,h,lw=0.4):
    r=h/2;c=0.55228475;s=page.new_shape()
    s.draw_line(P(x+r,y),P(x+w-r,y))
    s.draw_bezier(P(x+w-r,y),P(x+w-r+c*r,y),P(x+w,y+r-c*r),P(x+w,y+r))
    s.draw_bezier(P(x+w,y+r),P(x+w,y+r+c*r),P(x+w-r+c*r,y+h),P(x+w-r,y+h))
    s.draw_line(P(x+w-r,y+h),P(x+r,y+h))
    s.draw_bezier(P(x+r,y+h),P(x+r-c*r,y+h),P(x,y+r+c*r),P(x,y+r))
    s.draw_bezier(P(x,y+r),P(x,y+r-c*r),P(x+r-c*r,y),P(x+r,y))
    s.finish(color=(0,0,0),width=lw*MM,closePath=True);s.commit()
def did(x,y,s,size=2.5):
    w=tw(s,size)+2.0
    page.draw_rect(pymupdf.Rect(x*MM,(y-3.3)*MM,(x+w)*MM,(y+0.3)*MM),color=None,fill=(1,1,1))
    txt(x+0.9,y-1.0,s,size)
def ctext(cx,cy,lines,size=3.4,step=None):
    step=step or size*1.5
    y0=cy-(len(lines)-1)*step/2+size*0.36
    for i,s in enumerate(lines):txt(cx,y0+i*step,s,size,"center")
def process(x,y,w,h,lines,size=3.2,sub=False):
    rect(x,y,w,h)
    if sub: line(x+2.5,y,x+2.5,y+h);line(x+w-2.5,y,x+w-2.5,y+h)
    ctext(x+w/2,y+h/2,lines,size)
def data(x,y,w,h,lines,size=3.1,sl=6.0):
    poly([(x+sl,y),(x+w,y),(x+w-sl,y+h),(x,y+h)],close=True)
    ctext(x+w/2,y+h/2,lines,size)
def decision(cx,cy,w,h,lines,size=3.2):
    poly([(cx,cy-h/2),(cx+w/2,cy),(cx,cy+h/2),(cx-w/2,cy)],close=True)
    ctext(cx,cy,lines,size)

CX=142
capsule(CX-27,38,54,14);ctext(CX,45,["Начало"],3.5);did(CX-24,38,"A04")
arrow([(CX,52),(CX,62)])
data(CX-56,62,112,22,["Вх.: history_ — стек выполненных команд","Пр.: —","Вых.: —"]);did(CX-53,62,"B04")
arrow([(CX,84),(CX,94)])
decision(CX,106,68,24,["Стек пуст?","history_.empty()"]);did(CX-30,97,"D04")
arrow([(CX-34,106),(CX-46,106)]);txt(CX-40,103.4,"Да",3.0,"center")
capsule(36,99,60,14);ctext(66,106,["Исключение","NotFoundException"],2.9,4.0);did(39,99,"D02")
arrow([(CX,118),(CX,128)]);txt(CX+2.2,124,"Нет",3.0)
process(CX-56,128,112,16,["ф. Stack::at(1)","Доступ к команде с вершины стека"],3.2,True);did(CX-53,128,"F04")
arrow([(CX,144),(CX,154)])
process(CX-64,154,128,22,["ф. Command::undo()","Отмена команды, находящейся на","вершине стека: history_.at(1)->undo()"],3.2,True);did(CX-61,154,"H04")
arrow([(CX,176),(CX,186)])
process(CX-56,186,112,18,["ф. Stack::remove(1)","Удаление команды из стека","после успешной отмены"],3.2,True);did(CX-53,186,"K04")
arrow([(CX,204),(CX,214)])
capsule(CX-27,214,54,14);ctext(CX,221,["Конец"],3.5);did(CX-24,214,"L04")

NX=250
def note(y,attach_y,lines,right_x):
    line(attach_y[0]+1.0,attach_y[1],right_x+2.5,attach_y[1],0.3)
    line(right_x+2.5,attach_y[1],right_x+2.5,attach_y[1]-3.0,0.3)
    rows(right_x+5.0,y,lines,2.9,4.1)
note(64,(CX+56,72),["history_ — Stack<std::unique_ptr<Command>>","(контейнер из Stack.h, позиция 1 —","вершина стека). В стеке хранятся","команды, уже выполненные над базой","данных; каждая команда умеет себя","отменять (полиморфный undo())."],235)
note(102,(CX+34,106),["Если стек пуст, отменять нечего:","метод выбрасывает исключение","NotFoundException (Exceptions.h)","и завершается."],235)
note(130,(CX+56,136),["at(1) возвращает ссылку на элемент","с вершины стека (позиция 1);","команда из стека не извлекается."],235)
note(160,(CX+64,168),["Вызывается виртуальный undo()","команды. Для ApplyOrderCommand::undo()","это order_->revert(db) — возврат","прежних данных — и затем","PersonnelDatabase::removeLastOrder() —","удаление последней записи журнала."],235)
note(196,(CX+56,196),["Если undo() выбросил исключение,","remove(1) не выполняется: команда","остаётся в стеке и целостность","истории команд не нарушается."],235)

TX,TY=36,247
line(TX-2,TY-6.5,TX-2,TY+20.5,0.3)
rows(TX,TY,["Метод CommandManager::undo() отменяет последнее выполненное действие.","Команда извлекается с вершины стека history_ и отменяется полиморфным",
            "вызовом undo(), после чего элемент стека удаляется методом remove(1).","Удаление выполняется отдельным шагом, поэтому исключение в undo()",
            "не нарушает целостность истории: команда остаётся в стеке и отмена","может быть повторена."],2.8,4.2)

# графа 1 основной надписи: наименование объекта + вид документа (СТП 3.1.4.2)
ctext(331,263,["Отмена последнего действия","Схема алгоритма","CommandManager::undo"],3.4,4.1)
doc.save(OUT,garbage=4,deflate=True);print("saved",OUT)
