#include "MessageCtrl.h"

namespace Upp {

MessageCtrl::MessageCtrl()
: hascustomstyle(false)
, animate(false)
, append(true)
, icon(true)
, copyable(false)
, dismissonescape(false)
, place(MessageBox::Place::TOP)
{
}

MessageCtrl& MessageCtrl::SetStyle(const MessageBox::Style& s)
{
	customstyle    = s;
	hascustomstyle = true;
	return *this;
}

MessageCtrl& MessageCtrl::ResetStyle()
{
	hascustomstyle = false;
	return *this;
}

MessageBox& MessageCtrl::Create()
{
	messages.RemoveIf([this](int i) { return messages[i].IsDiscarded(); });
	MessageBox& m = messages.Add();
	m.Placement(place)
	 .UseIcon(icon)
	 .Copyable(copyable)
	 .DismissOnEscape(dismissonescape);
	if(hascustomstyle)
		m.SetStyle(customstyle);
	return m;
}

void MessageCtrl::Remove(const MessageBox* m)
{
	if(!m)
		return;
	messages.RemoveIf([this, m](int i) { return &messages[i] == m; });
}

void MessageCtrl::Clear(const Ctrl* c)
{
	if(!c)
		messages.Clear();
	else
		messages.RemoveIf([this, c](int i) {
			return messages[i].IsDiscarded() || messages[i].GetHost() == c;
		});
}

MessageBox* MessageCtrl::Find(const String& id, const Ctrl* c)
{
	int i = FindMatch(messages, [&id, c](const MessageBox& m) {
		return !m.IsDiscarded() && m.GetId() == id && (!c || m.GetHost() == c);
	});
	return i >= 0 ? &messages[i] : nullptr;
}

MessageBox* MessageCtrl::Last(const Ctrl* c)
{
	for(int i = messages.GetCount() - 1; i >= 0; i--)
		if(!messages[i].IsDiscarded() && (!c || messages[i].GetHost() == c))
			return &messages[i];
	return nullptr;
}

bool MessageCtrl::IsEmpty(const Ctrl* c) const
{
	return FindMatch(messages, [c](const MessageBox& m) {
		return !m.IsDiscarded() && (!c || m.GetHost() == c);
	}) < 0;
}

MessageCtrl& MessageCtrl::Show(Ctrl& c, MessageBox::Type type, const String& s,
                               Event<const String&> link, Event<int> action,
                               int secs, bool usecross,
                               int idr, const char *lr,
                               int idm, const char *lm,
                               int idl, const char *ll)
{
	MessageBox& msg = Create();
	msg.MessageType(type).UseCross(usecross);
	if(lr)
		msg.ButtonR(idr, lr);
	if(lm)
		msg.ButtonM(idm, lm);
	if(ll)
		msg.ButtonL(idl, ll);
	msg.WhenLink   = pick(link);
	msg.WhenAction = pick(action);
	msg.Set(c, s, animate, append, secs);
	return *this;
}

MessageCtrl& MessageCtrl::Information(Ctrl& c, const String& s, Event<const String&> link, int secs)
{
	return Show(c, MessageBox::Type::INFORMATION, s, pick(link), Null, secs, true);
}

MessageCtrl& MessageCtrl::Warning(Ctrl& c, const String& s, Event<const String&> link)
{
	return Show(c, MessageBox::Type::WARNING, s, pick(link), Null, 0, true);
}

MessageCtrl& MessageCtrl::OK(Ctrl& c, const String& s, Event<const String&> link)
{
	return Show(c, MessageBox::Type::SUCCESS, s, pick(link), Null, 0, true);
}

MessageCtrl& MessageCtrl::Error(Ctrl& c, const String& s, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), Null, 0, true);
}

MessageCtrl& MessageCtrl::Custom(Ctrl& c, const String& s, Event<const String&> link, int secs)
{
	return Show(c, MessageBox::Type::CUSTOM, s, pick(link), Null, secs, true);
}

MessageCtrl& MessageCtrl::AskYesNo(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::QUESTION, s, pick(link), pick(action), 0, false,
	            IDNO, t_("No"), 0, nullptr, IDYES, t_("Yes"));
}

MessageCtrl& MessageCtrl::AskYesNoCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::QUESTION, s, pick(link), pick(action), 0, false,
	            IDCANCEL, t_("Cancel"), IDNO, t_("No"), IDYES, t_("Yes"));
}

MessageCtrl& MessageCtrl::AskRetryCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::QUESTION, s, pick(link), pick(action), 0, false,
	            IDCANCEL, t_("Cancel"), 0, nullptr, IDRETRY, t_("Retry"));
}

MessageCtrl& MessageCtrl::AskAbortRetry(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::QUESTION, s, pick(link), pick(action), 0, false,
	            IDRETRY, t_("Retry"), 0, nullptr, IDABORT, t_("Abort"));
}

MessageCtrl& MessageCtrl::AskAbortRetryIgnore(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::QUESTION, s, pick(link), pick(action), 0, false,
	            IDIGNORE, t_("Ignore"), IDRETRY, t_("Retry"), IDABORT, t_("Abort"));
}

MessageCtrl& MessageCtrl::ErrorOKCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDCANCEL, t_("Cancel"), 0, nullptr, IDOK, t_("OK"));
}

MessageCtrl& MessageCtrl::ErrorYesNo(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDNO, t_("No"), 0, nullptr, IDYES, t_("Yes"));
}

MessageCtrl& MessageCtrl::ErrorYesNoCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDCANCEL, t_("Cancel"), IDNO, t_("No"), IDYES, t_("Yes"));
}

MessageCtrl& MessageCtrl::ErrorRetryCancel(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDCANCEL, t_("Cancel"), 0, nullptr, IDRETRY, t_("Retry"));
}

MessageCtrl& MessageCtrl::ErrorAbortRetry(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDRETRY, t_("Retry"), 0, nullptr, IDABORT, t_("Abort"));
}

MessageCtrl& MessageCtrl::ErrorAbortRetryIgnore(Ctrl& c, const String& s, Event<int> action, Event<const String&> link)
{
	return Show(c, MessageBox::Type::FAILURE, s, pick(link), pick(action), 0, false,
	            IDIGNORE, t_("Ignore"), IDRETRY, t_("Retry"), IDABORT, t_("Abort"));
}

}