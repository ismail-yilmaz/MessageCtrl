#include "MessageCtrl.h"

#define IMAGECLASS MessageCtrlImg
#define IMAGEFILE <MessageCtrl/MessageCtrl.iml>
#include <Draw/iml_source.h>

namespace Upp {

namespace {

constexpr int AnimTickMs     = 15;
constexpr int AnimDurationMs = 150;

Button::Style CrossStyle()
{
	Button::Style s = Button::StyleNormal();
	int cnt = min(4, MessageCtrlImg::GetCount());
	for(int i = 0; i < cnt; i++)
		s.look[i] = MessageCtrlImg::Get(i);
	s.pressoffset = Point(1, -1);
	return s;
}

int FindFramePos(Ctrl& c, bool append)
{
	int cnt   = c.GetFrameCount();
	int first = cnt;
	for(int i = 0; i < cnt; i++) {
		const CtrlFrame& fr = c.GetFrame(i);
		if(dynamic_cast<const ScrollBar*>(&fr) || dynamic_cast<const ScrollBars*>(&fr)) {
			first = i;
			break;
		}
	}
	if(!append) {
		for(int i = 0; i < first; i++)
			if(dynamic_cast<const MessageBox*>(&c.GetFrame(i)))
				return i;
	}
	return first;
}

Size GetFrameSize(CtrlFrame* fr)
{
	Size fsz(0, 0);
	if(fr)
		fr->FrameAddSize(fsz);
	return fsz;
}

Size GetIconSize(const Image& img, bool use)
{
	if(!use || IsNull(img))
		return Size(0, 0);
	Size isz = img.GetSize();
	if(isz.cx <= 0 || isz.cy <= 0)
		return Size(0, 0);
	int maxsz = Ctrl::VertLayoutZoom(16);
	return isz.cx >= isz.cy ? GetRatioSize(isz, maxsz, 0) : GetRatioSize(isz, 0, maxsz);
}

Size GetCloseSize(const Button::Style& st)
{
	Size isz = st.look[0].Is<Image>()
	           ? st.look[0].To<Image>().GetSize()
	           : Size(0, 0);
	int cs = isz.cx > 0 ? clamp(isz.cx, Zx(10), Zx(16)) : Zx(12);
	return Size(cs, cs);
}

int GetCopySize()
{
	return max(Zy(20), Draw::GetStdFontCy() + Zy(4));
}

int GetLabelWidth(const String& s)
{
	int fcy = Draw::GetStdFontCy();
	return max(Zx(24), 2 * fcy + GetTextSize(s, StdFont()).cx);
}

Size GetActionSize(const Ctrl& c, Size prf, int defbcy, int maxcx)
{
	const Button *btn = dynamic_cast<const Button*>(&c);
	const Option *opt = btn ? nullptr : dynamic_cast<const Option*>(&c);
	int  maxcy = max(defbcy, Ctrl::VertLayoutZoom(96));
	Size stdsz = (btn || opt) ? Size(0, 0) : c.GetStdSize();
	Size minsz = (btn || opt) ? Size(0, 0) : c.GetMinSize();

	int bcx = prf.cx;
	if(bcx <= 0) {
		if(btn)
			bcx = GetLabelWidth(btn->GetLabel());
		else
		if(opt)
			bcx = GetLabelWidth(opt->GetLabel());
		else
		if(stdsz.cx > 0 && stdsz.cx < INT_MAX / 2)
			bcx = stdsz.cx;
		else
		if(minsz.cx > 0 && minsz.cx < INT_MAX / 2)
			bcx = minsz.cx;
		else
			bcx = Zx(64);
		if(maxcx > 0)
			bcx = min(bcx, maxcx);
	}

	int bcy = prf.cy;
	if(bcy <= 0) {
		if(btn || opt)
			bcy = defbcy;
		else
		if(stdsz.cy > 0 && stdsz.cy < INT_MAX / 2)
			bcy = stdsz.cy;
		else
		if(minsz.cy > 0 && minsz.cy < INT_MAX / 2)
			bcy = minsz.cy;
		else
			bcy = defbcy;
		bcy = min(bcy, maxcy);
	}

	return Size(bcx, bcy);
}

String FormatQTF(const String& msg, Color ink)
{
	String s = "[g";
	if(!IsNull(ink) && ink != SColorText())
		s << "@(" << int(ink.GetR()) << '.' << int(ink.GetG()) << '.' << int(ink.GetB()) << ')';
	s << ' ' << msg;
	return s;
}

}

MessageBox::Style MessageBox::Style::Default(Type t)
{
	Style s;
	s.frame = &FieldFrame();
	s.paper = SColorFace();
	s.ink   = SColorText();
	s.copy  = CtrlImg::copy();
	s.close = CrossStyle();

	switch(t) {
	case Type::INFORMATION:
		s.paper = Blend(SColorFace(), LtBlue(), 48);
		s.icon  = CtrlImg::information();
		break;
	case Type::QUESTION:
		s.paper = SColorPaper();
		s.icon  = CtrlImg::question();
		break;
	case Type::WARNING:
		s.paper = Blend(SColorFace(), Yellow(), 48);
		s.icon  = CtrlImg::exclamation();
		break;
	case Type::SUCCESS:
		s.paper = Blend(SColorFace(), Green(), 48);
		s.icon  = CtrlImg::information();
		break;
	case Type::FAILURE:
		s.paper = Blend(SColorFace(), LtRed(), 48);
		s.icon  = CtrlImg::error();
		break;
	case Type::CUSTOM:
		break;
	}

	return s;
}

MessageBox::MessageBox()
: hascustomstyle(false)
, cross(false)
, useicon(true)
, usecopy(false)
, dismissonescape(false)
, animated(false)
, discarded(false)
, arranged(false)
, msgtype(Type::INFORMATION)
, place(Place::TOP)
{
	NoTransparent();

	qtf.NoSb();
	qtf.VCenter();
	qtf.WhenLink = [this](const String& url) { WhenLink(url); };

	copy.Tip(t_("Copy message"));
	copy.Transparent();
	copy.WhenAction = [this] { CopyToClipboard(); };

	close.Tip(t_("Close"));
	close.WhenAction = [this] { TriggerAction(IDOK); };

	ApplyStyle();
}

MessageBox::~MessageBox()
{
	WhenDiscard.Clear();
	Discard();
}

MessageBox& MessageBox::UseCross(bool b)
{
	cross = b;
	if(host && !discarded) {
		if(cross)
			Add(close);
		else
			close.Remove();
		SyncLive();
	}
	return *this;
}

MessageBox& MessageBox::UseIcon(bool b)
{
	useicon = b;
	SyncLive();
	return *this;
}

MessageBox& MessageBox::Placement(Place pl)
{
	place = pl;
	SyncLive();
	return *this;
}

MessageBox& MessageBox::MessageType(Type t)
{
	msgtype = t;
	ApplyStyle();
	if(host && !discarded && !rawmsg.IsEmpty())
		qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	SyncLive();
	return *this;
}

MessageBox& MessageBox::Icon(Image img)
{
	customicon = pick(img);
	ApplyStyle();
	SyncLive();
	return *this;
}

MessageBox& MessageBox::Background(Color c)
{
	custompaper = c;
	ApplyStyle();
	Refresh();
	return *this;
}

MessageBox& MessageBox::Ink(Color c)
{
	customink = c;
	ApplyStyle();
	if(host && !discarded && !rawmsg.IsEmpty())
		qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	Refresh();
	return *this;
}

MessageBox& MessageBox::SetStyle(const Style& s)
{
	custompaper    = Null;
	customink      = Null;
	customicon     = Null;
	customstyle    = s;
	hascustomstyle = true;
	ApplyStyle();
	if(host && !discarded && !rawmsg.IsEmpty())
		qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	SyncLive();
	return *this;
}

MessageBox& MessageBox::ResetStyle()
{
	hascustomstyle = false;
	custompaper    = Null;
	customink      = Null;
	customicon     = Null;
	ApplyStyle();
	if(host && !discarded && !rawmsg.IsEmpty())
		qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	SyncLive();
	return *this;
}

MessageBox& MessageBox::Copyable(bool b)
{
	usecopy = b;
	if(host && !discarded) {
		if(usecopy)
			Add(copy);
		else
			copy.Remove();
		SyncLive();
	}
	return *this;
}

MessageBox& MessageBox::SetLegacyButton(int idx, int id, const String& s)
{
	LegacyButton& b = legacy[idx];
	b.id = id;
	b.ctrl.SetLabel(s);
	b.ctrl.WhenAction = [this, id] { TriggerAction(id); };
	if(host && !discarded) {
		if(!IsNull(s))
			Add(b.ctrl);
		else
			b.ctrl.Remove();
		SyncLive();
	}
	return *this;
}

MessageBox& MessageBox::Action(const String& label, Event<> cb, bool dismiss)
{
	ActionItem& a = actions.Add();
	a.owned.Create();
	a.owned->SetLabel(label);
	a.ctrl     = ~a.owned;
	a.callback = pick(cb);
	a.dismiss  = dismiss;

	ActionItem *p = &a;
	a.owned->WhenAction = [this, p] {
		if(discarded)
			return;
		Event<> fn = p->callback;
		if(p->dismiss)
			Discard();
		fn();
	};

	if(host && !discarded) {
		Add(*a.ctrl);
		SyncLive();
	}
	return *this;
}

MessageBox& MessageBox::Action(Ctrl& ctrl, Size sz)
{
	int i = FindMatch(actions, [&ctrl](const ActionItem& a) { return a.ctrl == &ctrl; });
	ActionItem& a = i >= 0 ? actions[i] : actions.Add();
	if(i < 0)
		a.ctrl = &ctrl;
	if(sz.cx > 0)
		a.size.cx = sz.cx;
	if(sz.cy > 0)
		a.size.cy = sz.cy;

	if(host && !discarded) {
		Ctrl *old = ctrl.GetParent();
		if(old != this) {
			Add(ctrl);
			if(old)
				old->RefreshLayout();
		}
		SyncLive();
	}
	return *this;
}

void MessageBox::ApplyStyle()
{
	style = hascustomstyle ? customstyle : Style::Default(msgtype);

	if(!IsNull(custompaper))
		style.paper = custompaper;
	if(!IsNull(customink))
		style.ink = customink;
	if(!IsNull(customicon))
		style.icon = customicon;

	CtrlFrame& f = style.frame ? *style.frame : NullFrame();
	if(&GetFrame() != &f)
		SetFrame(f);

	close.SetStyle(style.close);
	copy.SetImage(style.copy);
}

void MessageBox::AttachWidgets()
{
	qtf.Remove();
	copy.Remove();
	close.Remove();
	for(LegacyButton& b : legacy)
		b.ctrl.Remove();
	for(ActionItem& a : actions)
		if(a.ctrl && a.ctrl->GetParent() == this)
			a.ctrl->Remove();

	Add(qtf);
	if(usecopy)
		Add(copy);
	if(cross)
		Add(close);
	for(LegacyButton& b : legacy)
		if(!IsNull(b.ctrl.GetLabel()))
			Add(b.ctrl);
	for(ActionItem& a : actions)
		if(a.ctrl)
			Add(*a.ctrl);
}

void MessageBox::SyncLive()
{
	lastcx   = -1;
	arranged = false;
	if(Ctrl *p = host ? ~host : GetParent())
		if(!discarded) {
			p->RefreshLayout();
			p->RefreshParentLayout();
			Refresh();
		}
}

void MessageBox::TriggerAction(int id)
{
	if(discarded)
		return;
	Event<int> fn = WhenAction;
	Discard();
	fn(id);
}

void MessageBox::CopyToClipboard()
{
	String txt = ParseQTF(rawmsg).GetPlainText().ToString();
	WriteClipboardText(txt);
	copy.Tip(t_("Copied!"));
	WhenCopy(txt);
}

void MessageBox::Set(Ctrl& c, const String& msg, bool animate, bool append, int secs)
{
	tcb.Kill();
	animcb.Kill();
	animated = false;
	lastcx   = -1;
	arranged = false;

	if(Ctrl *p = host ? ~host : GetParent()) {
		p->RemoveFrame(*this);
		if(p != &c) {
			p->RefreshLayoutDeep();
			p->RefreshParentLayout();
		}
	}

	host      = &c;
	discarded = false;
	rawmsg    = msg;

	ApplyStyle();
	copy.Tip(t_("Copy message"));
	qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	AttachWidgets();

	int  ccx    = c.GetSize().cx;
	bool doanim = animate && c.IsOpen() && c.IsVisible() && ccx > 0;
	animated    = doanim;
	Measure(ccx);
	Arrange(ccx);
	animheight  = doanim ? 0 : headcy + GetFrameSize(style.frame).cy;

	int pos = FindFramePos(c, append);
	if(pos < c.GetFrameCount())
		c.InsertFrame(pos, *this);
	else
		c.AddFrame(*this);

	if(doanim) {
		animstart = msecs();
		c.RefreshLayout();
		animcb.Set(AnimTickMs, [this] { AnimateStep(); });
	}
	else {
		c.RefreshLayout();
		c.RefreshParentLayout();
	}

	int duration = clamp(secs, 0, 24 * 3600) * 1000;
	if(duration > 0)
		tcb.Set(duration, [this] { Discard(); });
}

MessageBox& MessageBox::UpdateText(const String& msg)
{
	rawmsg = msg;
	copy.Tip(t_("Copy message"));
	qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	SyncLive();
	return *this;
}

void MessageBox::Discard()
{
	if(discarded)
		return;
	discarded  = true;
	animated   = false;
	animheight = 0;
	lastcx     = -1;
	arranged   = false;
	tcb.Kill();
	animcb.Kill();

	Event<> fn = WhenDiscard;
	WhenDiscard.Clear();

	for(ActionItem& a : actions)
		if(a.ctrl && a.ctrl->GetParent() == this)
			a.ctrl->Remove();

	Ptr<Ctrl> p = host ? ~host : GetParent();
	host = nullptr;
	if(p) {
		p->RemoveFrame(*this);
		p->RefreshLayoutDeep();
		p->RefreshParentLayout();
	}

	fn();
}

void MessageBox::AnimateStep()
{
	if(discarded || !animated)
		return;

	Ptr<Ctrl> p = host ? ~host : GetParent();
	if(!p) {
		animated = false;
		return;
	}

	int targeth = headcy + GetFrameSize(style.frame).cy;
	int elapsed = msecs(animstart);
	if(elapsed >= AnimDurationMs) {
		animated   = false;
		animheight = targeth;
		Arrange(lastcx >= 0 ? lastcx : p->GetSize().cx);
		p->RefreshLayout();
		p->RefreshParentLayout();
		Refresh();
		return;
	}

	double t    = clamp(double(elapsed) / AnimDurationMs, 0.0, 1.0);
	double ease = 1.0 - sqr(1.0 - t);
	int    newh = fround(ease * targeth);
	if(newh != animheight) {
		animheight = newh;
		p->RefreshLayout();
	}
	animcb.Set(AnimTickMs, [this] { AnimateStep(); });
}

bool MessageBox::Measure(int cx)
{
	if(cx == lastcx)
		return false;

	lastcx   = cx;
	arranged = false;

	Size fsz    = GetFrameSize(style.frame);
	int  fcy    = Draw::GetStdFontCy();
	int  gap    = max(Zx(4), fcy / 4);
	int  pady   = Zy(4);
	int  defbcy = max(Zy(20), fcy + Zy(6));
	int  maxcx  = cx > 0 ? max(Zx(64), cx / 2) : Zx(240);

	Size isz = GetIconSize(style.icon, useicon);
	lpos = Zx(4) + (isz.cx > 0 ? isz.cx + Zx(4) : 0);

	rpos = Zx(4);
	int maxbcy = defbcy;

	if(cross) {
		Size csz = GetCloseSize(style.close);
		rpos += csz.cx + gap;
		maxbcy = max(maxbcy, csz.cy);
	}
	if(usecopy) {
		int csz = GetCopySize();
		rpos += csz + gap;
		maxbcy = max(maxbcy, csz);
	}
	for(const LegacyButton& b : legacy)
		if(!IsNull(b.ctrl.GetLabel()))
			rpos += GetLabelWidth(b.ctrl.GetLabel()) + gap;
	for(const ActionItem& a : actions)
		if(a.ctrl && a.ctrl->GetParent() == this && a.ctrl->IsShown()) {
			Size asz = a.owned ? Size(GetLabelWidth(a.owned->GetLabel()), defbcy)
			                   : GetActionSize(*a.ctrl, a.size, defbcy, maxcx);
			rpos += asz.cx + gap;
			maxbcy = max(maxbcy, asz.cy);
		}

	int minview = max(VertLayoutZoom(28) - fsz.cy, maxbcy + 2 * pady);
	int maxview = max(minview, VertLayoutZoom(160) - fsz.cy);
	int textcx  = cx - fsz.cx - lpos - rpos;

	if(cx <= 0 || textcx <= 0)
		headcy = minview;
	else
		headcy = clamp(qtf.GetHeight(textcx) + 2 * pady, minview, maxview);
	return true;
}

void MessageBox::Arrange(int cx)
{
	arranged = true;

	int  fcy    = Draw::GetStdFontCy();
	int  gap    = max(Zx(4), fcy / 4);
	int  pady   = Zy(4);
	int  defbcy = max(Zy(20), fcy + Zy(6));
	int  maxcx  = cx > 0 ? max(Zx(64), cx / 2) : Zx(240);
	int  rx     = Zx(4);
	bool slide  = animated && place == Place::TOP;

	auto put = [&](Ctrl& c, int bcx, int bcy) {
		int off = (headcy - bcy) / 2;
		if(slide)
			c.RightPos(rx, bcx).BottomPos(headcy - off - bcy, bcy);
		else
			c.RightPos(rx, bcx).TopPos(off, bcy);
		rx += bcx + gap;
	};

	if(cross) {
		Size csz = GetCloseSize(style.close);
		put(close, csz.cx, csz.cy);
	}
	if(usecopy) {
		int csz = GetCopySize();
		put(copy, csz, csz);
	}
	for(LegacyButton& b : legacy)
		if(!IsNull(b.ctrl.GetLabel()))
			put(b.ctrl, GetLabelWidth(b.ctrl.GetLabel()), defbcy);
	for(int i = actions.GetCount() - 1; i >= 0; i--) {
		ActionItem& a = actions[i];
		if(!a.ctrl || a.ctrl->GetParent() != this || !a.ctrl->IsShown())
			continue;
		Size asz = a.owned ? Size(GetLabelWidth(a.owned->GetLabel()), defbcy)
		                   : GetActionSize(*a.ctrl, a.size, defbcy, maxcx);
		put(*a.ctrl, asz.cx, asz.cy);
	}

	int qcy = max(0, headcy - 2 * pady);
	if(slide)
		qtf.HSizePos(lpos, rpos).BottomPos(pady, qcy);
	else
		qtf.HSizePos(lpos, rpos).TopPos(pady, qcy);
}

void MessageBox::FrameAddSize(Size& sz)
{
	if(discarded)
		return;
	Measure(sz.cx);
	int h = headcy + GetFrameSize(style.frame).cy;
	sz.cy += animated ? min(animheight, h) : h;
}

void MessageBox::FrameLayout(Rect& r)
{
	if(discarded)
		return;
	int cx = r.GetWidth();
	Measure(cx);
	if(!arranged)
		Arrange(cx);
	int h  = headcy + GetFrameSize(style.frame).cy;
	int cy = animated ? min(animheight, h) : h;
	cy = clamp(cy, 0, max(0, r.GetHeight()));
	switch(place) {
	case Place::TOP:
		LayoutFrameTop(r, this, cy);
		break;
	case Place::BOTTOM:
		LayoutFrameBottom(r, this, cy);
		break;
	}
}

void MessageBox::Paint(Draw& w)
{
	Size sz = GetSize();
	w.DrawRect(Rect(sz), IsNull(style.paper) ? SColorFace() : style.paper);

	Size isz = GetIconSize(style.icon, useicon);
	if(isz.cx > 0 && isz.cy > 0) {
		int yhead = (animated && place == Place::TOP) ? (sz.cy - headcy) : 0;
		w.DrawImage(Zx(4), yhead + (headcy - isz.cy) / 2, isz.cx, isz.cy, style.icon);
	}
}

bool MessageBox::Key(dword key, int count)
{
	if(key == K_ESCAPE && dismissonescape && !discarded) {
		Discard();
		return true;
	}
	return ParentCtrl::Key(key, count);
}

void MessageBox::Skin()
{
	ParentCtrl::Skin();
	ApplyStyle();
	if(!rawmsg.IsEmpty())
		qtf.SetQTF(FormatQTF(rawmsg, style.ink));
	SyncLive();
}

}