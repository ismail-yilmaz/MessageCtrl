topic "MessageCtrl";
[i448;a25;kKO9;2 $$1,0#37138531426314131252341829483380:class]
[l288;2 $$2,2#27521748481378242620020725143825:desc]
[0 $$3,0#96390100711032703541132217272105:end]
[H6;0 $$4,0#05600065144404261032431302351956:begin]
[i448;a25;kKO9;2 $$5,0#37138531426314131252341829483370:item]
[l288;a4;*@5;1 $$6,6#70004532496200323422659154056402:requirement]
[l288;i1121;b17;O9;~~~.1408;2 $$7,0#10431211400427159095818037425705:param]
[i448;b42;O9;2 $$8,8#61672508125594000341940100500538:tparam]
[b42;2 $$9,9#13035079074754324216151401829390:normal]
[2 $$0,0#00000000000000000000000000000000:Default]
[{_}%EN-US 
[ {{10000@(113.42.0) [s0; [*@7;4 MessageCtrl]]}}&]
[s3; &]
[s1;:Upp`:`:MessageCtrl`:`:class:%- [@(0.0.255)3 class][3 _][*3 MessageCtrl]&]
[s2; This class implements a messages manager. Messages are simple 
message boxes similar to prompts in that they can allow the same 
basic user actions. However, message boxes are not meant as a 
replacement for the traditional U`+`+ dialogs. The main difference 
between the messages and the prompts is that the message boxes 
are implemented as frames instead of dialogs, and are meant to 
be less intrusive, and non`-blocking.&]
[s0; &]
[s0; There are several types of messages:&]
[s0; &]
[s2;#i150;O0; [* Information]: Should be used to display common information.&]
[s2;#i150;O0; [* Warning]: Should be used to report non`-critical issues, 
to inform not everything is all right.&]
[s2;#i150;O0; [* OK]: Should be used to display successful operations.&]
[s2;#i150;O0; [* Question]: Should be used to ask for some interaction.&]
[s2;#i150;O0; [* Error]: Should be used to display critical application 
errors.&]
[s2;#i150;O0; [* Custom]: If the predefined notification types don`'t 
suit your needs, you can create one.&]
[s2;# &]
[s0; Messages use [^topic`:`/`/RichText`/srcdoc`/QTF`_en`-us^ QTF] 
texts. This allows for embedding hyperlinks in messages. It also 
means that in some cases the text messages should be escaped, 
using [^topic`:`/`/RichText`/src`/Utilities`_en`-us`#Upp`:`:DeQtf`(const char`*`)^ D
eQtf()] function.&]
[s0; &]
[s3;%- &]
[ {{10000F(128)G(128)@1 [s0; [* Public Method List]]}}&]
[s3;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Animation`(bool`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* Animation]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Enables or disables slide animation for message boxes. Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Top`(`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&]_
[* Top]()&]
[s2; Adds the message boxes to the top. Returns `*this for method 
chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Bottom`(`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* Bottom]()&]
[s2; Adds the message boxes to the bottom. Returns `*this for method 
chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Append`(bool`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* Append]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; By default, new messages are inserted as the top`-most or bottom`-most 
frames (depending on their alignment). This method changes the 
direction and appends the new messages at the `"end`" of message 
frames. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Icon`(bool`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* Icon]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Shows or hides the message icon. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:NoIcon`(`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* NoIcon]()&]
[s2; Hides the message icon. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Copyable`(bool`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* Copyable]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Enables or disables the clipboard copy button. Returns `*this 
for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:DismissOnEscape`(bool`):%- [_^Upp`:`:MessageCtrl^ MessageCtr
l][@(0.0.255) `&]_[* DismissOnEscape]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Enables or disables dismissing messages with K`_ESCAPE when 
focused. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:SetStyle`(const Upp`:`:MessageBox`:`:Style`&`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* SetStyle]([@(0.0.255) const]_[_^Upp`:`:MessageBox`:`:Style^ M
essageBox`::Style][@(0.0.255) `&]_[*@3 s])&]
[s2; Sets a default [_^Upp`:`:MessageBox`:`:Style^ MessageBox`::Style] 
for newly created messages. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:ResetStyle`(`):%- [_^Upp`:`:MessageCtrl^ MessageCtrl][@(0.0.255) `&
]_[* ResetStyle]()&]
[s2; Resets the default style back to MessageBox`::Style`::Default(). 
Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Information`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<const Upp`:`:String`&`>`,int`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* Information]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 l
ink]_`=_Null, [@(0.0.255) int]_[*@3 secs]_`=_[@(0.0.255) 0])&]
[s5;:Upp`:`:MessageCtrl`:`:Warning`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* Warning]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 l
ink]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:OK`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* OK]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 l
ink]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:Error`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* Error]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 l
ink]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:Custom`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<const Upp`:`:String`&`>`,int`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* Custom]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 l
ink]_`=_Null, [@(0.0.255) int]_[*@3 secs]_`=_[@(0.0.255) 0])&]
[s2; Adds an informative message to [%-*@3 c] with the text [%-*@3 s]. 
[%-*@3 link] can be used to set up a hyperlink action. [%-*@3 secs] 
is available for Information() and Custom(), and specifies the 
duration of display in seconds (0 disables auto`-dismiss). Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:AskYesNo`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* AskYesNo]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:AskYesNoCancel`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* AskYesNoCancel]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c],
 [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:AskRetryCancel`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* AskRetryCancel]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c],
 [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:AskAbortRetry`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* AskAbortRetry]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:AskAbortRetryIgnore`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* AskAbortRetryIgnore]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c
], [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s2; Adds a question message to [%-*@3 c] with the text [%-*@3 s]. [%-*@3 action] 
should be used to handle the user response. [%-*@3 link] can be 
used to set up a hyperlink action. Returns `*this for method 
chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:ErrorOKCancel`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorOKCancel]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:ErrorYesNo`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorYesNo]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], 
[@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:ErrorYesNoCancel`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorYesNoCancel]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c
], [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:ErrorRetryCancel`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorRetryCancel]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c
], [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:ErrorAbortRetry`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorAbortRetry]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c],
 [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s5;:Upp`:`:MessageCtrl`:`:ErrorAbortRetryIgnore`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,Upp`:`:Event`<int`>`,Upp`:`:Event`<const Upp`:`:String`&`>`):%- [_^Upp`:`:MessageCtrl^ M
essageCtrl][@(0.0.255) `&]_[* ErrorAbortRetryIgnore]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_
[*@3 c], [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 s], 
[_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[*@3 action], [_^Upp`:`:Event^ Event]<[@(0.0.255) c
onst]_[_^Upp`:`:String^ String][@(0.0.255) `&]>_[*@3 link]_`=_Null)&]
[s2; Adds an error message to [%-*@3 c] with the text [%-*@3 s]. [%-*@3 action] 
should be used to handle the user response. [%-*@3 link] can be 
used to set up a hyperlink action. Returns `*this for method 
chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Create`(`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&]_
[* Create]()&]
[s2; Creates a new [_^Upp`:`:MessageBox^ MessageBox] configured with 
the current defaults. Call Set() on the returned instance to 
display it.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Remove`(const Upp`:`:MessageBox`*`):%- [@(0.0.255) void]_[* Re
move]([@(0.0.255) const]_[_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `*]_[*@3 m])&]
[s2; Removes the message [%-*@3 m].&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Clear`(const Upp`:`:Ctrl`*`):%- [@(0.0.255) void]_[* Clear]([@(0.0.255) c
onst]_[_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `*]_[*@3 c]_`=_nullptr)&]
[s2; Clears the messages attached to [%-*@3 c]. Passing a nullptr will 
clear all the messages.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Find`(const Upp`:`:String`&`,const Upp`:`:Ctrl`*`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `*]_[* Find]([@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&
]_[*@3 id], [@(0.0.255) const]_[_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `*]_[*@3 c]_`=_nullptr)&]
[s2; Returns the first active message matching [%-*@3 id] (optionally 
restricted to [%-*@3 c]), or nullptr.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:Last`(const Upp`:`:Ctrl`*`):%- [_^Upp`:`:MessageBox^ Message
Box][@(0.0.255) `*]_[* Last]([@(0.0.255) const]_[_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `*]_[*@3 c]_
`=_nullptr)&]
[s2; Returns the most recently created active message (optionally 
restricted to [%-*@3 c]), or nullptr.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:IsAnimated`(`)const:%- [@(0.0.255) bool]_[* IsAnimated]()_[@(0.0.255) c
onst]&]
[s2; Returns true if slide animation is enabled.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:IsAppending`(`)const:%- [@(0.0.255) bool]_[* IsAppending]()_[@(0.0.255) c
onst]&]
[s2; Returns true if new messages are appended at the `"end`" of 
message frames.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:HasIcon`(`)const:%- [@(0.0.255) bool]_[* HasIcon]()_[@(0.0.255) c
onst]&]
[s2; Returns true if icons are enabled for newly created messages.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:IsCopyable`(`)const:%- [@(0.0.255) bool]_[* IsCopyable]()_[@(0.0.255) c
onst]&]
[s2; Returns true if the clipboard copy button is enabled for newly 
created messages.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:IsEmpty`(const Upp`:`:Ctrl`*`)const:%- [@(0.0.255) bool]_[* Is
Empty]([@(0.0.255) const]_[_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `*]_[*@3 c]_`=_nullptr)_[@(0.0.255) c
onst]&]
[s2; Returns true if there are no active messages attached to [%-*@3 c]. 
Passing a nullptr checks all messages.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageCtrl`:`:GetPlacement`(`)const:%- [_^Upp`:`:MessageBox`:`:Place^ Mess
ageBox`::Place]_[* GetPlacement]()_[@(0.0.255) const]&]
[s2; Returns the current placement mode (TOP or BOTTOM) for newly 
created messages.&]
[s3; &]
[s3;%- &]
[ {{10000F(128)G(128)@1 [s0; [* Constructor detail]]}}&]
[s3;%- &]
[s5;:Upp`:`:MessageCtrl`:`:MessageCtrl`(`):%- [* MessageCtrl]()&]
[s2; Default constructor.&]
[s3; ]]