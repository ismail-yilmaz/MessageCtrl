#include <MessageCtrl/MessageCtrl.h>

using namespace Upp;

class Messages : public TopWindow {
	MessageCtrl msg;
	DocEdit     editor;
	Option      dontshow;
	DropList    env;
	Button      clear;
	Button      custom;
	Button      test;
	int         step = 0;

	void Log(const String& s)
	{
		editor.Insert(editor.GetLength(), (s + '\n').ToWString());
		editor.SetCursor(editor.GetLength());
	}

	String SyncText() const
	{
		return Format("[b Syncing (%s)]: step %d", ~env, step);
	}

	void AdvanceSync(MessageBox& mb)
	{
		if(step > 3) {
			mb.Discard();
			return;
		}
		if(step < 3) {
			step++;
			mb.UpdateText(SyncText());
			return;
		}
		step++;
		mb.ResetStyle()
		  .MessageType(MessageBox::Type::SUCCESS)
		  .UpdateText("[b Sync complete.]");
	}

	void ShowCustom()
	{
		if(MessageBox *mb = msg.Find("sync", &editor)) {
			AdvanceSync(*mb);
			return;
		}

		MessageBox::Style st = MessageBox::Style::Default(MessageBox::Type::CUSTOM);
		st.frame = &ThinOutsetFrame();
		st.paper = Blend(SColorFace(), Magenta(), 40);
		st.icon  = CtrlImg::information();

		step = 1;
		MessageBox& mb = msg.Create();
		mb.Id("sync")
		  .Placement(MessageBox::Place::BOTTOM)
		  .UseIcon()
		  .Copyable(false)
		  .SetStyle(st)
		  .UseCross()
		  .DismissOnEscape()
		  .Action(env, Zx(110))
		  .Action("Next", [this] {
			if(MessageBox *m = msg.Find("sync", &editor))
				AdvanceSync(*m);
		  }, false);
		mb.WhenDiscard = [this] {
			step = 0;
			Log("Sync banner closed.");
		};
		mb.Set(editor, SyncText(), true, true);
	}

	void ShowAll()
	{
		msg.Animation()
		   .Copyable()
		   .DismissOnEscape()
		   .Icon()
		   .Top()
		   .Information(*this,
		                "This is a time-constrained information message. It will disappear in 5 seconds.",
		                Null,
		                5)
		   .OK(*this, "This is a success message.");

		if(!bool(~dontshow)) {
			msg.Warning(*this, "This is a warning message.");
			if(MessageBox *mb = msg.Last(this))
				mb->Action(dontshow);
		}

		msg.Error(*this, "This is an error message.");
		if(MessageBox *mb = msg.Last(this)) {
			mb->Action("Retry", [this] {
				Log("Retry clicked.");
			});
			mb->WhenCopy = [this](const String& txt) {
				Log("Copied: " + txt);
			};
		}

		msg.Bottom().NoIcon()
		   .AskYesNo(editor,
		             "This is a question box 'in' the text editor with "
		             "[^https://www.ultimatepp.org^ link]"
		             " support. Would you like to continue?",
		             [this](int id) {
			             if(id == IDYES)
				             Log("You've chosen 'yes'");
			             else
			             if(id == IDNO)
				             Log("You've chosen 'no'");
		             },
		             [](const String& url) { LaunchWebBrowser(url); });
	}

public:
	Messages()
	{
		Title("U++ Message Boxes (Passive Notifications)");
		SetRect(0, 0, 680, 480);
		Sizeable().Zoomable().CenterScreen();
		SetMinSize(Size(420, 200));

		dontshow.SetLabel("Don't show again");
		dontshow << [this] {
			Log(Format("dontshow = %d", int(~dontshow)));
		};

		env.Add("staging").Add("production").GoBegin();
		env << [this] {
			if(step <= 3)
				if(MessageBox *mb = msg.Find("sync", &editor))
					mb->UpdateText(SyncText());
		};

		clear.SetLabel("Clear") << [this] {
			msg.Clear();
			step = 0;
		};
		custom.SetLabel("Custom") << [this] {
			ShowCustom();
		};
		test.SetLabel("Test") << [this] {
			ShowAll();
		};

		Add(editor.HSizePosZ().VSizePosZ(0, 32));
		Add(clear.LeftPosZ(4, 72).BottomPosZ(4, 24));
		Add(custom.RightPosZ(80, 76).BottomPosZ(4, 24));
		Add(test.RightPosZ(4, 72).BottomPosZ(4, 24));
	}
};

GUI_APP_MAIN
{
	Messages().Run();
}