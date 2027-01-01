#ifndef _Message_Message_h_
#define _Message_Message_h_

#include <CtrlLib/CtrlLib.h>

#ifdef MessageBox
#undef MessageBox
#endif

#define IMAGECLASS MessageCtrlImg
#define IMAGEFILE <MessageCtrl/MessageCtrl.iml>
#include <Draw/iml_header.h>

namespace Upp {

class MessageBox : public FrameCtrl<ParentCtrl> {
public:
	enum class Type  { INFORMATION, WARNING, QUESTION, SUCCESS, FAILURE, CUSTOM };
	enum class Place { TOP, BOTTOM };

	struct Style {
		CtrlFrame*    frame = nullptr;
		Color         paper;
		Color         ink;
		Image         icon;
		Image         copy;
		Button::Style close;

		static Style Default(Type t);
	};

	MessageBox();
	virtual ~MessageBox();

	MessageBox& UseCross(bool b = true);
	MessageBox& UseIcon(bool b = true);
	MessageBox& Placement(Place pl);
	MessageBox& MessageType(Type t);
	MessageBox& Icon(Image img);
	MessageBox& Background(Color c);
	MessageBox& Ink(Color c);
	MessageBox& SetStyle(const Style& s);
	MessageBox& ResetStyle();

	MessageBox& Id(const String& id)                                       { msgid = id; return *this; }
	MessageBox& Copyable(bool b = true);
	MessageBox& DismissOnEscape(bool b = true)                             { dismissonescape = b; return *this; }

	MessageBox& ButtonR(int id, const String& s)                           { return SetLegacyButton(0, id, s); }
	MessageBox& ButtonM(int id, const String& s)                           { return SetLegacyButton(1, id, s); }
	MessageBox& ButtonL(int id, const String& s)                           { return SetLegacyButton(2, id, s); }
	MessageBox& Action(const String& label, Event<> cb, bool dismiss = true);
	MessageBox& Action(Ctrl& ctrl, Size sz = Null);
	MessageBox& Action(Ctrl& ctrl, int cx, int cy = 0)                     { return Action(ctrl, Size(cx, cy)); }

	void        Set(Ctrl& c, const String& msg, bool animate = false, bool append = false, int secs = 0);
	MessageBox& UpdateText(const String& msg);
	void        Discard();

	bool          IsDiscarded() const                                      { return discarded; }
	Ctrl*         GetHost() const                                          { return host; }
	const String& GetId() const                                            { return msgid; }
	Type          GetType() const                                          { return msgtype; }
	Place         GetPlacement() const                                     { return place; }
	const Style&  GetStyle() const                                         { return style; }

	Event<int>           WhenAction;
	Event<const String&> WhenLink;
	Event<const String&> WhenCopy;
	Event<>              WhenDiscard;

	void FrameLayout(Rect& r) override;
	void FrameAddSize(Size& sz) override;
	void Paint(Draw& w) override;
	bool Key(dword key, int count) override;
	void Skin() override;

private:
	struct LegacyButton {
		Button ctrl;
		int    id = 0;
	};

	struct ActionItem {
		Ptr<Ctrl>   ctrl;
		One<Button> owned;
		Event<>     callback;
		Size        size    { 0, 0 };
		bool        dismiss = false;
	};

	MessageBox& SetLegacyButton(int idx, int id, const String& s);
	void        ApplyStyle();
	void        AttachWidgets();
	void        SyncLive();
	void        TriggerAction(int id);
	void        CopyToClipboard();
	void        AnimateStep();
	bool        Measure(int cx);
	void        Arrange(int cx);

	Ptr<Ctrl>         host;
	RichTextCtrl      qtf;
	TimeCallback      tcb;
	TimeCallback      animcb;
	Button            close;
	Button            copy;
	LegacyButton      legacy[3];
	Array<ActionItem> actions;
	Style             style;
	Style             customstyle;
	String            rawmsg;
	String            msgid;
	Image             customicon;
	Color             custompaper;
	Color             customink;
	int               animstart  = 0;
	int               animheight = 0;
	int               lastcx     = -1;
	int               headcy     = 0;
	int               lpos       = 0;
	int               rpos       = 0;
	bool              hascustomstyle:1;
	bool              cross:1;
	bool              useicon:1;
	bool              usecopy:1;
	bool              dismissonescape:1;
	bool              animated:1;
	bool              discarded:1;
	bool              arranged:1;
	Type              msgtype;
	Place             place;
};

class MessageCtrl {
public:
	MessageCtrl();

	MessageCtrl&      Animation(bool b = true)       { animate = b; return *this; }
	MessageCtrl&      Top()                          { place = MessageBox::Place::TOP; return *this; }
	MessageCtrl&      Bottom()                       { place = MessageBox::Place::BOTTOM; return *this; }
	MessageCtrl&      Append(bool b = true)          { append = b; return *this; }
	MessageCtrl&      Icon(bool b = true)            { icon = b; return *this; }
	MessageCtrl&      NoIcon()                       { return Icon(false); }
	MessageCtrl&      Copyable(bool b = true)        { copyable = b; return *this; }
	MessageCtrl&      DismissOnEscape(bool b = true) { dismissonescape = b; return *this; }
	MessageCtrl&      SetStyle(const MessageBox::Style& s);
	MessageCtrl&      ResetStyle();

	MessageBox&       Create();
	void              Remove(const MessageBox* m);
	void              Clear(const Ctrl* c = nullptr);

	MessageBox*       Find(const String& id, const Ctrl* c = nullptr);
	MessageBox*       Last(const Ctrl* c = nullptr);

	bool              IsAnimated() const             { return animate; }
	bool              IsAppending() const            { return append; }
	bool              HasIcon() const                { return icon; }
	bool              IsCopyable() const             { return copyable; }
	bool              IsEmpty(const Ctrl* c = nullptr) const;
	MessageBox::Place GetPlacement() const           { return place; }

	// Informative messages.
	MessageCtrl&      Information(Ctrl& c, const String& s, Event<const String&> link = Null, int secs = 0);
	MessageCtrl&      Warning(Ctrl& c, const String& s, Event<const String&> link = Null);
	MessageCtrl&      OK(Ctrl& c, const String& s, Event<const String&> link = Null);
	MessageCtrl&      Error(Ctrl& c, const String& s, Event<const String&> link = Null);
	MessageCtrl&      Custom(Ctrl& c, const String& s, Event<const String&> link = Null, int secs = 0);

	// Interactive messages.
	MessageCtrl&      AskYesNo(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      AskYesNoCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      AskRetryCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      AskAbortRetry(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      AskAbortRetryIgnore(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);

	MessageCtrl&      ErrorOKCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      ErrorYesNo(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      ErrorYesNoCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      ErrorRetryCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      ErrorAbortRetry(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);
	MessageCtrl&      ErrorAbortRetryIgnore(Ctrl& c, const String& s, Event<int> action, Event<const String&> link = Null);

private:
	MessageCtrl&      Show(Ctrl& c, MessageBox::Type type, const String& s,
	                       Event<const String&> link, Event<int> action,
	                       int secs, bool usecross,
	                       int idr = 0, const char *lr = nullptr,
	                       int idm = 0, const char *lm = nullptr,
	                       int idl = 0, const char *ll = nullptr);

	Array<MessageBox> messages;
	MessageBox::Style customstyle;
	bool              hascustomstyle:1;
	bool              animate:1;
	bool              append:1;
	bool              icon:1;
	bool              copyable:1;
	bool              dismissonescape:1;
	MessageBox::Place place;
};

}
#endif