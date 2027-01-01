topic "MessageBox";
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
[ {{10000@(113.42.0) [s0; [*@7;4 MessageBox]]}}&]
[s3; &]
[s1;:Upp`:`:MessageBox`:`:class:%- [@(0.0.255)3 class][3 _][*3 MessageBox][3 _:_][@(0.0.255)3 pu
blic][3 _][_^Upp`:`:FrameCtrl^3 FrameCtrl]<[_^Upp`:`:ParentCtrl^3 ParentCtrl]>&]
[s2; Represents a single frame`-based notification attached to a 
host Ctrl. Instances can be created via [_^Upp`:`:MessageCtrl^ MessageCtrl]`::Create
() or used directly. Supports custom styles, live text updates, 
optional copy and close buttons, legacy action buttons, and embedded 
controls.&]
[s3;%- &]
[ {{10000F(128)G(128)@1 [s0; [* Public Member List]]}}&]
[s3;%- &]
[s5;:Upp`:`:MessageBox`:`:Type`:`:enum:%- [@(0.0.255) enum class]_[* Type]_`{ 
INFORMATION, WARNING, QUESTION, SUCCESS, FAILURE, CUSTOM `}&]
[s2; Message type used to select the default paper color and icon.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Place`:`:enum:%- [@(0.0.255) enum class]_[* Place]_`{ 
TOP, BOTTOM `}&]
[s2; Edge of the host Ctrl where the message box is attached.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Style`:`:struct:%- [@(0.0.255) struct]_[* Style]&]
[s2; Visual appearance settings for a MessageBox:&]
[s2;#i150;O0; [* frame]: Frame drawn around the message box (FieldFrame() 
in Style`::Default()).&]
[s2;#i150;O0; [* paper]: Background fill color.&]
[s2;#i150;O0; [* ink]: Default QTF text color.&]
[s2;#i150;O0; [* icon]: Leading message icon.&]
[s2;#i150;O0; [* copy]: Icon for the copy button.&]
[s2;#i150;O0; [* close]: [_^Upp`:`:Button`:`:Style^ Button`::Style] for 
the close button.&]
[s2;# &]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Style`:`:Default`(Upp`:`:MessageBox`:`:Type`):%- [@(0.0.255) s
tatic]_[_^Upp`:`:MessageBox`:`:Style^ Style]_[* Default]([_^Upp`:`:MessageBox`:`:Type^ T
ype]_[*@3 t])&]
[s2; Returns the default Chameleon`-compatible Style for message 
type [%-*@3 t].&]
[s3; &]
[s3;%- &]
[ {{10000F(128)G(128)@1 [s0; [* Public Method List]]}}&]
[s3;%- &]
[s5;:Upp`:`:MessageBox`:`:UseCross`(bool`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* UseCross]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Shows or hides the close button. Clicking it discards the message 
box and invokes WhenAction(IDOK). Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:UseIcon`(bool`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* UseIcon]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Shows or hides the message icon. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Placement`(Upp`:`:MessageBox`:`:Place`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* Placement]([_^Upp`:`:MessageBox`:`:Place^ Place]_[*@3 pl])&]
[s2; Sets whether the frame attaches to the TOP or BOTTOM edge. Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:MessageType`(Upp`:`:MessageBox`:`:Type`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* MessageType]([_^Upp`:`:MessageBox`:`:Type^ Type]_[*@3 t])&]
[s2; Sets the message type and reapplies the style. Returns `*this 
for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Icon`(Upp`:`:Image`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* Icon]([_^Upp`:`:Image^ Image]_[*@3 img])&]
[s2; Overrides the icon on top of the current style. Returns `*this 
for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Background`(Upp`:`:Color`):%- [_^Upp`:`:MessageBox^ MessageBo
x][@(0.0.255) `&]_[* Background]([_^Upp`:`:Color^ Color]_[*@3 c])&]
[s2; Overrides the background color on top of the current style. 
Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Ink`(Upp`:`:Color`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* Ink]([_^Upp`:`:Color^ Color]_[*@3 c])&]
[s2; Overrides the QTF text color on top of the current style. Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:SetStyle`(const Upp`:`:MessageBox`:`:Style`&`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* SetStyle]([@(0.0.255) const]_[_^Upp`:`:MessageBox`:`:Style^ S
tyle][@(0.0.255) `&]_[*@3 s])&]
[s2; Applies a custom [%-*@3 s] and clears any prior Icon(), Background(), 
or Ink() overrides. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:ResetStyle`(`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* ResetStyle]()&]
[s2; Clears any custom style and overrides, reverting to Style`::Default() 
for the current type. Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Id`(const Upp`:`:String`&`):%- [_^Upp`:`:MessageBox^ MessageB
ox][@(0.0.255) `&]_[* Id]([@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&]_[*@3 id
])&]
[s2; Assigns an identifier used by MessageCtrl`::Find(). Returns `*this 
for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Copyable`(bool`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* Copyable]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; Shows or hides the clipboard copy button. Returns `*this for 
method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:DismissOnEscape`(bool`):%- [_^Upp`:`:MessageBox^ MessageBox][@(0.0.255) `&
]_[* DismissOnEscape]([@(0.0.255) bool]_[*@3 b]_`=_[@(0.0.255) true])&]
[s2; When enabled, pressing K`_ESCAPE while focused calls Discard(). 
Returns `*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:ButtonR`(int`,const Upp`:`:String`&`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* ButtonR]([@(0.0.255) int]_[*@3 id], [@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]_[*@3 s])&]
[s5;:Upp`:`:MessageBox`:`:ButtonM`(int`,const Upp`:`:String`&`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* ButtonM]([@(0.0.255) int]_[*@3 id], [@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]_[*@3 s])&]
[s5;:Upp`:`:MessageBox`:`:ButtonL`(int`,const Upp`:`:String`&`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* ButtonL]([@(0.0.255) int]_[*@3 id], [@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]_[*@3 s])&]
[s2; Configures the right, middle, or left button with identifier 
[%-*@3 id] and label [%-*@3 s]. Clicking it discards the message 
box and invokes WhenAction([%-*@3 id]). Returns `*this for method 
chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Action`(const Upp`:`:String`&`,Upp`:`:Event`<`>`,bool`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* Action]([@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&
]_[*@3 label], [_^Upp`:`:Event^ Event]<>_[*@3 cb], [@(0.0.255) bool]_[*@3 dismiss]_`=_[@(0.0.255) t
rue])&]
[s2; Adds a button labeled [%-*@3 label] that invokes [%-*@3 cb]. If 
[%-*@3 dismiss] is true, the message box is discarded first. Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Action`(Upp`:`:Ctrl`&`,Upp`:`:Size`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* Action]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 ctrl], 
[_^Upp`:`:Size^ Size]_[*@3 sz]_`=_Null)&]
[s2; Embeds a non`-owning control [%-*@3 ctrl] with optional size [%-*@3 sz] 
(Null uses the control`'s preferred size). The caller must keep 
[%-*@3 ctrl] alive while the message box is active. Calling this 
again for the same [%-*@3 ctrl] updates positive dimensions. Returns 
`*this for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Action`(Ctrl`&`,int`,int`):%- MessageBox[@(0.0.255) `&] 
[* Action](Ctrl[@(0.0.255) `&] [*@3 ctrl], [@(0.0.255) int] [*@3 cx], [@(0.0.255) int] 
[*@3 cy] [@(0.0.255) `=] [@3 0])&]
[s2; Convenience overload forwarding to Action([%-*@3 ctrl], Size([%-*@3 cx] 
, [%-*@3 cy] )). Avoid passing Null explicitly (use Action([%-*@3 ctrl]) 
instead). Returns `*this for method chaining.&]
[s3;%- &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Set`(Upp`:`:Ctrl`&`,const Upp`:`:String`&`,bool`,bool`,int`):%- [@(0.0.255) v
oid]_[* Set]([_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `&]_[*@3 c], [@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]_[*@3 msg], [@(0.0.255) bool]_[*@3 animate]_`=_[@(0.0.255) false], 
[@(0.0.255) bool]_[*@3 append]_`=_[@(0.0.255) false], [@(0.0.255) int]_[*@3 secs]_`=_[@(0.0.255) 0
])&]
[s2; Attaches the message box to [%-*@3 c] and displays QTF text [%-*@3 msg]. 
[%-*@3 animate] enables slide animation, [%-*@3 append] appends the 
frame instead of inserting at index 0, and [%-*@3 secs] sets an 
optional auto`-dismiss duration in seconds (0 disables it).&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:UpdateText`(const Upp`:`:String`&`):%- [_^Upp`:`:MessageBox^ M
essageBox][@(0.0.255) `&]_[* UpdateText]([@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&
]_[*@3 msg])&]
[s2; Replaces the displayed QTF message text in place. Returns `*this 
for method chaining.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:Discard`(`):%- [@(0.0.255) void]_[* Discard]()&]
[s2; Stops timers, detaches embedded Action() controls without deleting 
them, removes the frame from its host, and invokes WhenDiscard 
once.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:IsDiscarded`(`)const:%- [@(0.0.255) bool]_[* IsDiscarded]()_[@(0.0.255) c
onst]&]
[s2; Returns true if the message box has been discarded.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:GetHost`(`)const:%- [_^Upp`:`:Ctrl^ Ctrl][@(0.0.255) `*]_[* GetHo
st]()_[@(0.0.255) const]&]
[s2; Returns the attached host Ctrl, or nullptr.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:GetId`(`)const:%- [@(0.0.255) const]_[_^Upp`:`:String^ String][@(0.0.255) `&
]_[* GetId]()_[@(0.0.255) const]&]
[s2; Returns the identifier assigned via Id().&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:GetType`(`)const:%- [_^Upp`:`:MessageBox`:`:Type^ Type]_[* GetT
ype]()_[@(0.0.255) const]&]
[s2; Returns the message type.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:GetPlacement`(`)const:%- [_^Upp`:`:MessageBox`:`:Place^ Place
]_[* GetPlacement]()_[@(0.0.255) const]&]
[s2; Returns the placement mode (TOP or BOTTOM).&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:GetStyle`(`)const:%- [@(0.0.255) const]_[_^Upp`:`:MessageBox`:`:Style^ S
tyle][@(0.0.255) `&]_[* GetStyle]()_[@(0.0.255) const]&]
[s2; Returns the active Style.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:MessageBox`:`:WhenAction:%- [_^Upp`:`:Event^ Event]<[@(0.0.255) int]>_[* WhenAc
tion]&]
[s2; Invoked when a legacy button or the close button is clicked, 
passing its button ID.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:WhenLink:%- [_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]>_[* WhenLink]&]
[s2; Invoked when a QTF hyperlink is clicked.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:WhenCopy:%- [_^Upp`:`:Event^ Event]<[@(0.0.255) const]_[_^Upp`:`:String^ S
tring][@(0.0.255) `&]>_[* WhenCopy]&]
[s2; Invoked when message text is copied to the clipboard, passing 
the plain text.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:WhenDiscard:%- [_^Upp`:`:Event^ Event]<>_[* WhenDiscard]&]
[s2; Invoked once when the message box is discarded.&]
[s3; &]
[s0; Overridden Ctrl methods: FrameLayout(Rect`&), FrameAddSize(Size`&), 
Layout(), Paint(Draw`&), Key(dword, int), and Skin().&]
[s3; &]
[s3;%- &]
[ {{10000F(128)G(128)@1 [s0; [* Constructor detail]]}}&]
[s3;%- &]
[s5;:Upp`:`:MessageBox`:`:MessageBox`(`):%- [* MessageBox]()&]
[s2; Default constructor.&]
[s3; &]
[s4;%- &]
[s5;:Upp`:`:MessageBox`:`:`~MessageBox`(`):%- [@(0.0.255) virtual]_[* `~MessageBox]()&]
[s2; Calls Discard().&]
[s3; ]]