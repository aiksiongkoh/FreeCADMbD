<?xml version="1.0"?>

<st-source>
<time-stamp>From VisualWorks®, 7.5 of April 16, 2007 on November 17, 2026 at 4:52:28 pm</time-stamp>


<class>
<name>CommonDirectorySelectionDialog</name>
<environment>UI</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>directoryName title volumeName volumeNames directoryNames subDirectoryName directoryMustExist openedDialog directoryLabel path partMoveBy rememberedPaths oldVolume </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonDirectorySelectionDialog</class-id>
<body>This class is the superclass for a common file dialog that works across platforms.  The sole subclass should actually be used.  This class handles directory access

Instance Variables

directoryName &lt;String&gt; Name of the current directory
title &lt;String&gt;  Title for the window
volumeName &lt;String&gt; Name of the current volume (Windows Specific)
volumeNames &lt;Collection&gt; All volumes present on this system (Windows Specific)
directoryNames &lt;Collection&gt; Recently visited
subDirectoryName &lt;String&gt; Name of subdirectory visited
directoryMustExist &lt;Boolean&gt; If true, cannot create new directories
openedDialog &lt;Boolean&gt; If true, we are in dialog mode
directoryLabel &lt;String&gt; Name of directory
path &lt;String&gt; Current path
partMoveBy 
rememberedPaths &lt;Collection&gt; Recently visited directories
oldVolume &lt;String&gt; Last volume visited</body>
</comment>

<class>
<name>CommonListChooser</name>
<environment>UI</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>title message multipleSelect list initialSelection printSelector </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonListChooser</class-id>
<body>This class is a common (cross platform) list picker.  See the class side protocol for example usage

Instance Variables

title &lt;String&gt; Title for the window
message &lt;String&gt; Prompter message
multipleSelect &lt;Boolean&gt; If true, allow multi-select
list &lt;Collection&gt; The list of objects to choose from
initialSelection &lt;Number&gt; Index of initial selection
printSelector &lt;Symbol&gt; Unused</body>
</comment>

<class>
<name>EditorDialog</name>
<environment>StCAD.StDoc</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>editor </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<class>
<name>CommonMessageDialog</name>
<environment>UI</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>title button message iconStyle buttonStyle </inst-vars>
<class-inst-vars>buttonLabelList iconStyleList </class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonMessageDialog</class-id>
<body>This class is a more sophisticated common 'Warning' dialog.  See the class side protocol for example usage

Instance Variables:

	title	&lt;String&gt;	 Window title
	button	&lt;Number&gt;	Controls the number of buttons to use
	message	&lt;String&gt;	 Prompter message
	iconStyle	&lt;Symbol&gt;	Name of icon to use
	buttonStyle	&lt;Symbol&gt;	Image (if any) to use on button(s)</body>
</comment>

<class>
<name>CommonPrompter</name>
<environment>UI</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>message initialAnswer title </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonPrompter</class-id>
<body>This class represents a common (Cross Platform) prompter for input.  See the class side protocol for example usage

Instance Variables

message &lt;String&gt; The prompter message
initialAnswer &lt;String&gt; Default input
title &lt;String&gt; Window title</body>
</comment>

<class>
<name>Editor</name>
<environment>StCAD.StDoc</environment>
<super>UI.ApplicationModel</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>textEditorController textHolder adButton filename </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<name-space>
<name>StDoc</name>
<environment>Smalltalk</environment>
<private>false</private>
<imports>
			private Smalltalk.*
			</imports>
<category>System-Name Spaces</category>
<attributes>
<package>xDoc</package>
</attributes>
</name-space>

<shared-variable>
<name>CurrentDirectory</name>
<environment>UI.CommonDirectorySelectionDialog</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xDoc</package>
</attributes>
</shared-variable>

<class>
<name>AdButton</name>
<environment>StCAD.StDoc</environment>
<super>UI.ApplicationModel</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>adImage </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<class>
<name>CommonFileSelectionDialog</name>
<environment>UI</environment>
<super>UI.CommonDirectorySelectionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>filters filter fileNames fileName fileMustExist promptForOverwrite </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonFileSelectionDialog</class-id>
<body>This is a cross platform file selection dialog.  See the class side protocol for example usage, including adding of filters

Instance Variables

filters &lt;Collection&gt; Collection of all filters available
filter &lt;CommonFileFilter&gt; The filter being used
fileNames &lt;Collection&gt; All files in the current directory
fileName &lt;String&gt; Selected file name
fileMustExist  &lt;Boolean&gt; For file being entered - if true, it must exist already
promptForOverwrite &lt;Boolean&gt; If true, prompt user before saving to an existing file</body>
</comment>

<class>
<name>Item</name>
<environment>StCAD.StDoc</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<class>
<name>CommonFileFilter</name>
<environment>UI</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>filter description </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Portable Common-Dialogs</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<comment>
<class-id>UI.CommonFileFilter</class-id>
<body>This class holds filters used by the file dialog to filter current directory contents

Instance Variables:

	filter	&lt;Association&gt;	 A filter used to filter contents
	description	&lt;String&gt;	 name of filter (Word Doc, Parcel, etc)</body>
</comment>

<class>
<name>AdData</name>
<environment>StCAD.StDoc</environment>
<super>StCAD.StDoc.Item</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>company </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<shared-variable>
<name>AdxxxBy32s</name>
<environment>StCAD.StDoc.AdData</environment>
<private>false</private>
<constant>false</constant>
<category>ad</category>
<initializer>nil</initializer>
<attributes>
<package>xDoc</package>
</attributes>
</shared-variable>

<class>
<name>AdImage</name>
<environment>StCAD.StDoc</environment>
<super>StCAD.StDoc.AdData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>image http </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<shared-variable>
<name>AdxxxBy60s</name>
<environment>StCAD.StDoc.AdData</environment>
<private>false</private>
<constant>false</constant>
<category>ad</category>
<initializer>nil</initializer>
<attributes>
<package>xDoc</package>
</attributes>
</shared-variable>

<class>
<name>AdTitle</name>
<environment>StCAD.StDoc</environment>
<super>StCAD.StDoc.AdData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>title </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StDoc</category>
<attributes>
<package>xDoc</package>
</attributes>
</class>

<shared-variable>
<name>Titles</name>
<environment>StCAD.StDoc.AdData</environment>
<private>false</private>
<constant>false</constant>
<category>ad</category>
<initializer>nil</initializer>
<attributes>
<package>xDoc</package>
</attributes>
</shared-variable>

<shared-variable>
<name>CurrentVolume</name>
<environment>UI.CommonDirectorySelectionDialog</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xDoc</package>
</attributes>
</shared-variable>

<methods>
<class-id>UI.MenuBarButtonController</class-id> <category>StDoc</category>

<body package="xDoc" selector="redButtonPressedEvent:">redButtonPressedEvent: event 
	"About to open a menu, unlock the event queue 
	so that my window can process exposed and other 
	window events."

	self sensor windowSensor queueLocked: false.
	model isNil
		ifTrue: ["Old menu bar."
			self menuBarAction]
		ifFalse: [model hasSubmenu
				ifTrue: [self menuBarAction]
				ifFalse: [
					[| valueResult |
					view isInTransition: true.
					valueResult := model value.
					valueResult ~~ nil ifTrue: [self dispatchMenuSelection: valueResult]]
						ensure: [view isInTransition: false]]].
	self controlTerminate</body>

<body package="xDoc" selector="startUpWithMenuBarAction">startUpWithMenuBarAction
	"Startup control in the receiver and do the menu bar action."

	self controlInitialize.
	model isNil
		ifTrue: ["Old menu bar."
			self menuBarAction]
		ifFalse: [model hasSubmenu ifTrue: [self menuBarAction]].
	self controlTerminate</body>
</methods>


<methods>
<class-id>OS.Filename class</class-id> <category>StDoc</category>

<body package="xDoc" selector="volumeSeparator">volumeSeparator
	"Answer the platform's filename volume separator."

	^''</body>
</methods>


<methods>
<class-id>UI.CommonDirectorySelectionDialog class</class-id> <category>As yet unclassified</category>

<body package="xDoc" selector="constructPath:with:">constructPath: aString1 with: aString2
	| newString |
	( aString1 isNil or: [ aString1 isEmpty ] )
		ifTrue: [ ^ aString2 ]
		ifFalse: [ 	( ( newString := aString1 ) last = Filename volumeSeparator )
			ifTrue: [ newString := newString , self separator ].
			aString2 notNil
				ifTrue: [ 
					Object errorSignal
						handle: [:ex | ^newString last = Filename separator
								ifTrue: [ newString , aString2 ]
								ifFalse: [ newString, self separator, aString2 ] ]
						do: [^newString asFilename constructString: aString2]]
				ifFalse: [ ^newString ] ]</body>

<body package="xDoc" selector="currentDirectory">currentDirectory
	"Return the directory that the user last accessed from the directory or file selection dialogs. 
	This currently gets updated only when the user presses OK"

	CurrentDirectory isNil ifTrue: [ CurrentDirectory := self getDefaultDirectoryName ].
	^CurrentDirectory</body>

<body package="xDoc" selector="currentDirectory:">currentDirectory: aDirectory
	"Assign the directory that the user last accessed from the directory or file 
	selection dialogs.  This currently gets updated only when the user presses OK"

	CurrentDirectory := aDirectory</body>

<body package="xDoc" selector="currentVolume">currentVolume
	"Return the volume that the user last accessed from the directory or file selection dialogs.  
	This currently gets updated only when the user presses OK"

	( CurrentVolume isNil or: [ CurrentVolume isEmpty ] ) ifTrue: 
		[ CurrentVolume := self getDefaultVolumeName ].
	^CurrentVolume</body>

<body package="xDoc" selector="currentVolume:">currentVolume: aVolume
	"Assign the volume that the user last accessed from the directory or file selection dialogs.  
	This currently gets updated only when the user presses OK"

	CurrentVolume := aVolume</body>

<body package="xDoc" selector="getDefaultDirectoryName">getDefaultDirectoryName

	"Get the initial volume to the volume specified in the default directory."
	|temp dirName|

	dirName := ''.
	temp := Filename components: Filename defaultDirectory asString.
	temp removeFirst.
	temp do: [:anElement | dirName := dirName, self separator, anElement].
	^dirName, self separator</body>

<body package="xDoc" selector="getDefaultVolumeName">getDefaultVolumeName
	"Get the initial volume to the volume specified in the default directory."
	| volumeString |

	volumeString := ( Filename components: Filename defaultDirectory asString ) first.
	volumeString last ~= Filename separator 
		ifTrue: [ volumeString := volumeString , self separator ].
	^self getSystemVolumeNames 
		detect: [ :volume | volume match: volumeString ] 
		ifNone: [ ^self getSystemVolumeNames first ]</body>

<body package="xDoc" selector="getSystemVolumeNames">getSystemVolumeNames
	"Get the list of volumes available within the entire system.  This list of volumes is the default"

	^Filename volumes</body>

<body package="xDoc" selector="initialize">initialize
	"CommonDirectorySelectionDialog initialize"

	self currentVolume: nil.
	self currentDirectory: nil.</body>

<body package="xDoc" selector="labels">labels
	"Private - IDs for label and button widgets.  Used to pass font information to these static
	text widgets"

	^OrderedCollection withAll: #( 
		#pathLabel
		#volumeLabel
		#directoryLabel
		#okButton
		#cancelButton )</body>

<body package="xDoc" selector="pathExists:">pathExists: aString
	"Check if a path string exists.  Return a boolean"
	| result pathString components |

	( aString isNil or: [ aString isEmpty ] ) ifTrue: [ ^false ].
	self separator notNil 
		ifTrue: [ ( aString occurrencesOf: Filename volumeSeparator ) &gt; 1
			ifTrue: [ ^false ] ].
	components := Filename components: aString. 
	 ( components first = '.' or: [ components first = '..' ] ) 
		ifTrue: [ 
			components first = '.' 
				ifTrue: [ pathString := self constructPath: self currentVolume 
					with: self currentDirectory ].
			components first = '..' 
				ifTrue: [ pathString := self constructPath: self currentVolume 
					with: self currentDirectory asFilename head ].
		components size &gt; 1
			ifTrue: [ 2 to: components size do: [ :anElement | 
				anElement = '.' ifFalse: [
					anElement = '..' 
						ifTrue: [ pathString := pathString asFilename head ]
						ifFalse: [ pathString := self constructPath: pathString with: ( components at: anElement ) ] ] ] ] ]
		ifFalse: [ pathString := aString ].

	Object errorSignal
		handle: [:ex | result := false. ex return]
		do: [result := pathString asFilename definitelyExists].

	^result</body>

<body package="xDoc" selector="separator">separator

	^String with: Filename separator</body>

<body package="xDoc" selector="updateCurrentPath">updateCurrentPath
	"Check if the CurrentVolume and CurrentDirectory is as valid path.  If not reset"

	( self currentVolume isEmpty )
		ifTrue: [ ( self pathExists: self currentDirectory )
			ifFalse: [ self currentVolume: self getDefaultVolumeName.
				self currentDirectory: self getDefaultDirectoryName ] ]
		ifFalse: [ ( self pathExists: ( self constructPath: self currentVolume with: self currentDirectory ) )
			ifFalse: [ self currentVolume: self getDefaultVolumeName.
				self currentDirectory: self getDefaultDirectoryName ] ]</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog class</class-id> <category>interface specs</category>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Directory' 
			#min: #(#{Core.Point} 502 352 ) 
			#max: #(#{Core.Point} 502 352 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 1014 736 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 21 259 480 286 ) 
					#name: #path 
					#model: #path ) 
				#(#{UI.SequenceViewSpec} 
					#layout: #(#{Graphics.Rectangle} 21 93 480 227 ) 
					#name: #directoryNamesWidget 
					#model: #directoryNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#{UI.ComboBoxSpec} 
					#layout: #(#{Graphics.Rectangle} 21 34 480 61 ) 
					#name: #volumeNamesWidget 
					#model: #volumeName 
					#comboList: #volumeNames ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 118 309 207 338 ) 
					#name: #okButton 
					#model: #okPressed 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 289 309 378 338 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 21 235 ) 
					#name: #pathLabel 
					#label: 'Path:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 21 69 ) 
					#name: #directoryLabel 
					#label: 'Directory:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 21 10 ) 
					#name: #volumeLabel 
					#label: 'Drive:' ) ) ) )</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog class</class-id> <category>interface opening</category>

<body package="xDoc" selector="openTitle:directoryName:">openTitle: titleString directoryName: directoryNameString 
	"
	| titleString directoryNameString | 
	titleString := 'Open an Assembly'. 
	directoryNameString := 'c:\vw5i4nc\koh\v07\a\resource'. 
	CommonDirectorySelectionDialog openTitle: titleString 
	directoryName: directoryNameString 
	"

	| inst |
	inst := self new.
	inst title: titleString.
	inst directoryName: directoryNameString.
	inst directoryMustExist: true.
	^inst open</body>
</methods>


<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>file utils</category>

<body package="xDoc" selector="buildPath:">buildPath: aPathElement
	"Private - Answer a path string 'volume:directory\aPathElement'.
	This element may be a file name or a subdirectory."
	| volumeString |

	( ( volumeString := self volumeName value ) last ~= Filename separator )
		ifTrue: [ volumeString := volumeString , self separator ].
	( aPathElement = '..' )
		ifTrue: [ ^self constructPath: volumeString
			with: self directoryName asFilename head ]
		ifFalse: [ ^self constructPath: ( self constructPath: volumeString with: self directoryName )
			with: aPathElement ]</body>

<body package="xDoc" selector="constructPath:with:">constructPath: aString1 with: aString2
	"Private - Answer a string which combine the path elements into a valid path string."

	^self class constructPath: aString1 with: aString2</body>

<body package="xDoc" selector="directoryPathIsValid:">directoryPathIsValid: pathString
	"Private - check if directory is valid path"
	| components index |

	index := self getVolumeFromPath: pathString.
	( index + 1 &lt;= pathString size )
		ifTrue: [
			components := Filename components: 
				( pathString copyFrom: index + 1 to: pathString size ).
			components do: [ :dir |	
				 dir ~= self separator
					ifTrue: [ ( self filenameIsValid: dir ) ifFalse: [ ^false ] ] ] ].
	^true</body>

<body package="xDoc" selector="enteredPath">enteredPath
	"Private - Handles input for user specified path."

	self builder keyboardProcessor focusIsShifting ifFalse: [ ^self ].
	self processEnteredPath</body>

<body package="xDoc" selector="filenameIsValid:">filenameIsValid: pathString
	"Private - Check to make sure the directory does not have illegal chars."

	( ( self stringHasWildcard: pathString ) or: 
	[ pathString includes: Filename volumeSeparator ] )
		ifFalse: [ pathString detect: [ :c | Filename defaultClass isBadCharacter: c ] 
			ifNone: [ ^true ] ].
	^false</body>

<body package="xDoc" selector="getVolumeFromPath:">getVolumeFromPath: pathString
	"Private -  take path components to see if the volume exists.  This method is to handle
	network path names which Filename components: does not recognize"

	( self volumeExists: ( Filename components: pathString ) first ) notNil
		ifTrue: [ ^( Filename components: pathString ) first size ]
		ifFalse: [ self volumeNames value do: [ :volume | | interval |
			interval :=  pathString findString: volume startingAt: 1 ignoreCase: true useWildcards: false.
			interval first = 1 ifTrue: [ ^interval last ] ] ].
	^0</body>

<body package="xDoc" selector="parsePath:accountForFilename:">parsePath: pathString accountForFilename: filenameExists
	"Private - Parse a directory path, including relative path, and paths with the volume specified"
	| volume  index directory pathComponents |

	index := self getVolumeFromPath: pathString.
	index = 0 
		ifTrue: [ volume := self volumeName value.
			pathComponents := Filename components: pathString.
			directory := self directoryName.

			( pathComponents first = '.' ) | ( pathComponents first = '..' ) 
				ifTrue: [ ( directory isEmpty or: [ ( Filename components: directory ) first = '.' ] )
						ifTrue: [ directory := self class currentDirectory.
							volume := self class currentVolume ].
					( Filename components: directory ) first = '..' 
						ifTrue: [ directory := self class currentDirectory asFilename head.
							volume := self class currentVolume ] ] ]
		ifFalse: [ volume := pathString copyFrom: 1 to: index.
			directory := self separator.
			pathComponents := OrderedCollection new.
			pathString size &gt; index
				ifTrue: [  pathComponents := Filename components: 
						( pathString copyFrom: index + 1 to: pathString size ) ] ].
	pathComponents size &gt; 0 ifTrue: [
		1 to: pathComponents size do: [ :currentIndex | | pathElement saveDirectory |
			pathElement := pathComponents at: currentIndex.
			pathElement = self separator
				ifTrue: [ directory := self separator ]
				ifFalse: [ pathElement = '..' 
					ifTrue:[ directory := directory asFilename head.
						directory last ~= Filename separator ifTrue: [ directory := directory , self separator ] ]
					ifFalse: [ pathElement = '.'
						ifFalse: [ saveDirectory := directory.
							directory := self constructPath: 
								( self constructPath: directory with: pathElement ) with: self separator.
							( ( (self pathExists: (self constructPath: volume with: directory ) )  and: 
							[ (self constructPath: volume with: directory ) asFilename isDirectory ] ) and:
							[ ( self stringHasWildcard: pathElement ) not ] )
								ifFalse: [ filenameExists 
									ifTrue: [
										directory := self constructPath: saveDirectory with: self separator.
										( self pathExists: volume , self separator ) 
											ifFalse: [ self setVolumeAsEmpty.
												directory := self separator ].
										self volumeName retractInterestsFor: self.
										self volumeName value: volume.
										self volumeName onChangeSend: #changedVolume to: self.
										directoryName := directory.
										^pathComponents size - ( currentIndex - 1 ) ]
									ifFalse: [ ^pathComponents size - ( currentIndex - 1 ) ] ] ] ] ] ] ].
	( self pathExists: volume )
		ifFalse: [ self setVolumeAsEmpty.
			directory := self separator ].
	self volumeName retractInterestsFor: self.
	self volumeName value: volume.
	self volumeName onChangeSend: #changedVolume to: self.
	directoryName := directory.
	^0</body>

<body package="xDoc" selector="pathExists:">pathExists: aString
"Private - check if path is valid, handle exceptions, and return a boolean"

	^self class pathExists: aString</body>

<body package="xDoc" selector="processEnteredPath">processEnteredPath
	"Private - Handles input for user specified path."
	| leftovers pathComponents |

	self path value isEmpty not 
		ifTrue: [  leftovers := self updatePath: self path value.
			self path retractInterestsFor: self.
			leftovers = 1	
				ifTrue: [ 
					pathComponents := Filename components: self path value.
					( self stringHasWildcard: pathComponents last )
						ifFalse: [ self okPressed ] ]."entering input = clicking OK button"
			leftovers = 0 "if valid string, clear input field"
				ifTrue: [ self okPressed ].
			( leftovers &gt; 1 and: [ self directoryMustExist = false ] )
				ifTrue: [ self okPressed ].
			self path onChangeSend: #enteredPath to: self ]</body>

<body package="xDoc" selector="stringHasWildcard:">stringHasWildcard: aString 
	"Private - check if string has * or # chars"

	^(aString includes: $*)
		or: [aString includes: $#]</body>

<body package="xDoc" selector="updatePath:">updatePath: aPathString
	"Private - Handles input for user specified path."
	| leftovers pathComponents|
  
	pathComponents := Filename components: aPathString . 
	leftovers := self parsePath: aPathString accountForFilename: self directoryMustExist not.
	( leftovers = 1 and: [ self stringHasWildcard: pathComponents last ] )
		ifTrue: [ self updateCurrentDirectoryContents: pathComponents last ]
		ifFalse: [ self updateCurrentDirectoryContents: nil.
			leftovers = 0 ifTrue: [ self path: ( self buildPath: String new ) ] ].
	^leftovers</body>

<body package="xDoc" selector="volumeExists:">volumeExists: aVolumeName
"Private - check if aVolumeName exists within volumeNames"
	| volumeString |

	( volumeString := aVolumeName ) last ~= Filename separator
		ifTrue: [ volumeString := volumeString , self separator ].
	( self stringHasWildcard: volumeString ) ifTrue: [ ^nil ].
	
	^self volumeNames value detect: [ :volume |  
		volumeString match: volume ] ifNone: [ 
		( volumeString includes: self separator )		
			ifTrue: [ ( self pathExists: volumeString )
				ifTrue: [ ^volumeString ]
				ifFalse: [ ^nil ] ] ].</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>events</category>

<body package="xDoc" selector="changedDirectory">changedDirectory
	"Private - The selection in the Directory list widget has occurred.  Update
	the input field with the revised path. "

	( self directoryNames selectionIndex = 0 )
	ifFalse: [ ( self directoryNames selection = '..' )
		ifTrue: [ self directoryName: '..' ]
		ifFalse: [ self directoryName: ( self constructPath: self directoryName 
			with: self directoryNames selection ) ] ]</body>

<body package="xDoc" selector="changedVolume">changedVolume
	"Private - The volume has so update the current directory as root."

	| newDir |
	self rememberedPaths at: oldVolume put: self directoryName.
	newDir := self rememberedPaths at: self volumeName value ifAbsent: [nil].
	self oldVolume: self volumeName value.
	( self pathExists: self volumeName value )
		ifTrue: [ newDir notNil
				ifTrue: [self directoryName: newDir]
				ifFalse: [self directoryName: self separator ]]
		ifFalse: [ "Drive is not valid eg empty floppy so set list as empty"
			directoryName := self separator.
			self setVolumeAsEmpty.
			self setDirectoryLabel ]</body>

<body package="xDoc" selector="keyboardEvent:">keyboardEvent: ev
	"Private - If the event is an escape then do a cancel"

	ev keyValue = Character esc
		ifTrue: [ self accept value: false.
				self closeRequest.
				^nil ].
	ev keyValue = Character cr
		ifTrue: [
			( self builder componentAt: #cancelButton ) widget controller =
				self builder keyboardProcessor currentConsumer
				ifTrue: [ 
					self accept value: false.
					self closeRequest.
					^nil ].

			( ( self builder componentAt: #directoryNamesWidget ) widget controller =
				self builder keyboardProcessor currentConsumer and: 
				[ self directoryNames selectionIndex ~= 0 ] )
				ifTrue: [ self changedDirectory.
					^nil ]
				ifFalse: [
					self builder keyboardProcessor forceGlobalAccept.
					( self builder componentAt: self getTextInputField ) 
						widget controller accept.
					self processEnteredPath.
					^nil ] ].
	^ev</body>

<body package="xDoc" selector="updateCurrentDirectoryContents:">updateCurrentDirectoryContents: filterString
"Private  - This method handles the interaction with the filing system when the user navigates through the directory structure. directoryNames, which hold the subdirectories within a particular directory, is updated with new values."

	| temp fullList list dList originalCursor entryFullPath |

	originalCursor := Cursor currentCursor.
	Cursor wait showWhile: [
	( self pathExists: self volumeName value )
	ifFalse: [ self setVolumeAsEmpty ]
	ifTrue:
		[ Filename errorReporter errorSignal
			handle: [:ex |
				directoryNames list: List new.
				originalCursor show.
				^nil ]
			do: [temp := ( self buildPath: String new ) asFilename.
					list := temp directoryContents asSortedCollection.
					fullList := ( temp filesMatching: '*' ) asSortedCollection].

		dList := List new.
		list with: fullList do: [ :directoryEntry :directoryEntryPath |
				entryFullPath := Filename concreteClass new named: directoryEntryPath.
			entryFullPath  isReadable
				ifTrue:[ entryFullPath isDirectory
					ifTrue: [ filterString isNil
						ifTrue:[ dList add: directoryEntry]
						ifFalse: [ ( filterString match: directoryEntry )
							ifTrue:[ dList add: directoryEntry ] ] ] ] ].

		( self directoryName asString match: self directoryName asFilename head ) 
			ifFalse: [ dList addFirst: '..' ]. "if not at top of dir hierarchy"
		directoryNames list: dList ] ]</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>accessing</category>

<body package="xDoc" selector="directoryMustExist">directoryMustExist
	"Answer a boolean value whether the dialog can specify a path to a non existent directory."

	^directoryMustExist</body>

<body package="xDoc" selector="directoryMustExist:">directoryMustExist: aBoolean
	"Assign aBoolean value whether the dialog can specify a path to a non existent directory."

	directoryMustExist := aBoolean</body>

<body package="xDoc" selector="directoryName">directoryName
	"Answer the directory which the dialog currently is referencing."

	^directoryName</body>

<body package="xDoc" selector="directoryName:">directoryName: aDirectory 
	"Assign the directory path the dialog box will point to. The 
	argument should be 
	of the format \path where \ is the current OS file separator. 
	Do not pass the volume."

	| wildcardPattern textInputString val |
	openedDialog
		ifTrue: 
			[Object errorSignal handle: [:ex | ex proceed]
				do: [val := aDirectory isEmpty not].
			val
				ifTrue: 
					[textInputString := (self perform: self getTextInputField) value.
					((self stringHasWildcard: textInputString)
						and: [(Filename components: textInputString) size = 1])
						ifTrue: [wildcardPattern := textInputString]
						ifFalse: [wildcardPattern := String new].
					self updatePath: (self constructPath: aDirectory with: wildcardPattern)]]
		ifFalse: [directoryName := aDirectory]</body>

<body package="xDoc" selector="directoryNames">directoryNames
	"Private - List of current subdirectories within current hierarchy"

	^directoryNames</body>

<body package="xDoc" selector="directoryNames:">directoryNames: aNamesList
	"Private - Assign a list of current subdirectories within current hierarchy"

	directoryNames := aNamesList</body>

<body package="xDoc" selector="getTextInputField">getTextInputField
	"Private"

	^#path</body>

<body package="xDoc" selector="oldVolume">oldVolume

	^oldVolume</body>

<body package="xDoc" selector="oldVolume:">oldVolume: aValue

	oldVolume := aValue</body>

<body package="xDoc" selector="path">path
	"Client supplied fully specified path"

	^path</body>

<body package="xDoc" selector="path:">path: aString
	"Client supplied fully specified path"

	self path value: aString</body>

<body package="xDoc" selector="rememberedPaths">rememberedPaths

	^rememberedPaths</body>

<body package="xDoc" selector="rememberedPaths:">rememberedPaths: aValue

	rememberedPaths := aValue</body>

<body package="xDoc" selector="separator">separator
	"OS specific separator as a String"

	^self class separator</body>

<body package="xDoc" selector="setDirectoryLabel">setDirectoryLabel
	"Private - Update the label which specifies the current path"
	| newPath |

	self builder notNil
		ifTrue: [ 	
			newPath :=  self buildPath: String new.
			newPath ~= self path value
				ifTrue: [ self path: newPath ] ]</body>

<body package="xDoc" selector="title">title
	"Return the string that is to be displayed on the dialog's title bar"

	^title</body>

<body package="xDoc" selector="title:">title: aTitle
	"Assign the string that is to be displayed on the dialog's title bar"

	title := aTitle</body>

<body package="xDoc" selector="volumeName">volumeName
	"The current volume value"

	^volumeName</body>

<body package="xDoc" selector="volumeName:">volumeName: aVolume
	"Set volume for inital display of dialog.  The argument must be a member of the current
	 collection of volumes; otherwise the default volume is used."

	openedDialog 
		ifTrue: [
			aVolume ~= self volumeName value ifTrue: [ 
				( self volumeExists: aVolume )
					ifTrue: [ self volumeName value: aVolume ]
					ifFalse: [ self volumeName value isNil 
						ifTrue: [ self volumeName value: self class currentVolume ]
						ifFalse: [ ( self volumeExists: self volumeName value ) notNil
							ifTrue: [ self volumeName value: self volumeName value ]
							ifFalse: [ self volumeName value: self class currentVolume ] ] ] ] ]
		ifFalse: [ self volumeName value: aVolume ]</body>

<body package="xDoc" selector="volumeNames">volumeNames
	"Private - current list of volume names which appear in the volumes combo box"

	^volumeNames</body>

<body package="xDoc" selector="volumeNames:">volumeNames: aVolumeNameCollection
	"Private - Assign the collection of volumes which can be selected in File Dialog."

	volumeNames := aVolumeNameCollection asValue</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	super initialize.
	directoryNames := SelectionInList new.
	volumeName := '' asValue.
	volumeNames := Filename volumes asList asValue.
	path := '' asValue.
	directoryName := ''.
	directoryMustExist := true.
	openedDialog := false.
	rememberedPaths := Dictionary new</body>

<body package="xDoc" selector="initializeNotification">initializeNotification
	"Private - update dependencies"

	self volumeName onChangeSend: #changedVolume to: self.
	self path onChangeSend: #enteredPath to: self.
	(self builder componentAt: #directoryNamesWidget) widget controller setDispatcher:
		(UIDispatcher new doubleClick: [self changedDirectory]).
	self builder keyboardProcessor
			keyboardHook:  [:ev :ctrl | self keyboardEvent: ev].
	self title isNil ifFalse: [ self builder window label: self title ].</body>

<body package="xDoc" selector="initVolumeAndDirectory">initVolumeAndDirectory
	"private - initialize and check the volume and directory values from client."
	| tempArray |

	self class updateCurrentPath.
	self path notNil
		ifTrue: [ ( self pathExists: self path value )
			ifTrue: [ ^self updatePath: self path value ] ].
	tempArray := self setInitialState: self volumeName value directoryName: self directoryName.
	self volumeName retractInterestsFor: self.
	self volumeName value: ( tempArray at: 1 ).
	directoryName := tempArray at: 2.
	self oldVolume: self volumeName value.
	self rememberedPaths at: self oldVolume put: directoryName.
	self volumeName onChangeSend: #changedVolume to: self.
	( ( ( Filename components: directoryName ) first = '.' or: 
	[ ( Filename components: directoryName ) first = '..' ] )
		ifTrue: [ ( self parsePath: directoryName
			accountForFilename: false ) ~= 0 ]
		ifFalse: [ ( self parsePath: ( self buildPath: String new )
			accountForFilename: false ) ~= 0 ] )
			ifTrue: [ self volumeName value: self class currentVolume.
				directoryName := self class currentDirectory ].
	self updatePath: self directoryName</body>

<body package="xDoc" selector="setInitialState:directoryName:">setInitialState: volume directoryName: directory
"Private - setup initial volume and directory depending upon user info provided.
 This method guarantees that both the volume and directory will have a value,
 although it does not check for validity."
	| tempVolume tempDirectory components |

	tempVolume := nil.
	tempDirectory := nil.
	directory isEmpty
		ifTrue: [  volume isEmpty "vol but no dir, so root"
			ifFalse: [ tempVolume := volume.
				tempDirectory := self separator ] ] 
		ifFalse: [ components := Filename components: directory. 
			 ( ( components first = '.' or: [ components first = '..' ] ) or: [ volume isEmpty ] )
				ifTrue: [ tempVolume := self class currentVolume.
					components first = '.' ifTrue: [ tempDirectory := self class currentDirectory ].
					components first = '..' ifTrue: [ tempDirectory := self class currentDirectory asFilename head ].
					tempDirectory notNil
						ifTrue: [ components size &gt; 1
							ifTrue: [ 2 to: components size do: [ :anElement | 
							tempDirectory := self constructPath: tempDirectory 
								with: ( components at: anElement ) ] ] ]
						ifFalse: [ tempDirectory := directory ] ]
				ifFalse: [ tempVolume := volume.
					tempDirectory := directory ] ].
	( self pathExists: ( self constructPath: tempVolume with: tempDirectory ) )
		ifFalse: [ tempVolume := self class currentVolume.
			tempDirectory := self class currentDirectory ].
	^Array with: tempVolume with: tempDirectory</body>

<body package="xDoc" selector="setLabels">setLabels
	"Open the dialog"

	| fontDesc charAttr textAttr label |
	self halt.
	label := ComposedText new.
	fontDesc := (TextAttributes defaultNoCopy characterAttributes defaultQueryFor: nil) copy.
	fontDesc pixelSize: (fontDesc pixelSize min: 16).
	charAttr := CharacterAttributes newWithDefaultAttributes.
	charAttr setDefaultQuery: fontDesc.
	textAttr := TextAttributes characterAttributes: charAttr.
	self class labels
		do: 
			[:component | 
			label := (self builder componentAt: component) widget label text string asComposedText.
			label textStyle: textAttr.
			label compositionWidth: label width.
			(self builder componentAt: component)
				label: label]</body>

<body package="xDoc" selector="setVolumeAsEmpty">setVolumeAsEmpty
	"Private - Found a volume that is not valid, eg floppy drive with no floppy.  Set the list of 
	directories as empty"

	directoryNames list: List new.</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>actions</category>

<body package="xDoc" selector="okPressed">okPressed
	"Private - Method handler for the open or save button."

	(self directoryMustExist)
	ifTrue: [ ( self pathExists: self path value )
		ifTrue: [ self accept value: true ]
		ifFalse: [ Dialog warn: '"' , self path value, '" does not exist.' ] ]
	ifFalse: [ 
		( self directoryPathIsValid: self path value ) 
			ifTrue: [ ^self accept value: true ].
		Dialog warn: '"' , self path value , '" is not a valid file path.' ]</body>

<body package="xDoc" selector="open">open
	"Open a Directory dialog box which allows the selection of a directory path.  
	If OK is pressed, then a string indiciating a full path is answered.  
	Cancel answers nil."
	| spec |

	self builder source: self.
	spec := self class interfaceSpecFor: #windowSpec.
	self allButOpenFrom:spec.
	self initializeNotification.
	self initVolumeAndDirectory.
	Filename volumeSeparator isNil
		ifTrue: [ ( self builder componentAt: #volumeNamesWidget ) beInvisible.
			( self builder componentAt: #volumeLabel ) beInvisible ].
	openedDialog := true.
	"self setLabels." "Don't know why this is here. It messes up the font size. ASKoh"
	"kludgy fix, must move part after open or list box defaults to wrong look policy"
	self postOpenBlock: [  :dialog :uiBuilder | 
		partMoveBy notNil ifTrue: [ ( self builder componentAt: #compPart ) moveBy: partMoveBy ] ].
	self builder openDialog.
	(self accept value)
		ifFalse: [ ^nil ]
		ifTrue: [ self saveDialogState.
			^(self constructPath: self path value 
				with: self separator ) ]</body>

<body package="xDoc" selector="saveDialogState">saveDialogState
	"Private - save the state so it can be restored next time the dialog is opened."

	self class currentDirectory: self directoryName.
	self class currentVolume: self volumeName value</body>
</methods>

<methods>
<class-id>UI.CommonDirectorySelectionDialog</class-id> <category>private</category>

<body package="xDoc" selector="widget:">widget: aWidget
	"Private - Set the widget for the receiver."

	^self loadFromWidget: aWidget</body>
</methods>


<methods>
<class-id>UI.CommonListChooser class</class-id> <category>As yet unclassified</category>

<body package="xDoc" selector="openMultiWith:">openMultiWith: aList
	^self openWith: aList multiSelect: true</body>

<body package="xDoc" selector="openWith:">openWith: aList
	^self openWith: aList multiSelect: false</body>

<body package="xDoc" selector="openWith:multiSelect:">openWith: aList multiSelect: aBoolean
	| inst | 
	inst := self new.
	inst list: aList.
	inst multipleSelect: aBoolean.
	^inst open</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: '' 
			#min: #(#Point 251 123 ) 
			#bounds: #(#Rectangle 515 451 766 574 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#TextEditorSpec 
					#layout: #(#Rectangle 12 23 234 58 ) 
					#name: #messageArea 
					#flags: 4 
					#model: #message 
					#isReadOnly: true ) 
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 9 43 239 57 ) 
					#name: #listWidget 
					#flags: 15 
					#model: #list 
					#multipleSelections: false 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 20 76 108 104 ) 
					#name: #okButton 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 139 76 227 104 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) ) ) )</body>

<body package="xDoc" selector="windowSpecMultipleSelect">windowSpecMultipleSelect
	"UIPainter new openOnClass: self andSelector: #windowSpecMultipleSelect"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: '' 
			#min: #(#Point 251 123 ) 
			#bounds: #(#Rectangle 515 451 766 574 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#TextEditorSpec 
					#layout: #(#Rectangle 12 23 234 58 ) 
					#name: #messageArea 
					#flags: 4 
					#model: #message 
					#isReadOnly: true ) 
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 9 43 239 57 ) 
					#name: #listWidget 
					#flags: 15 
					#model: #list 
					#multipleSelections: true 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 20 76 108 104 ) 
					#name: #okButton 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 139 76 227 104 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) ) ) )</body>
</methods>


<methods>
<class-id>UI.CommonListChooser</class-id> <category>private</category>

<body package="xDoc" selector="adjustLayout">adjustLayout
	"Private -  adjust the layout of the message label to span multiple lines and list widget
	to calculated list box height depending on the number of elements." 	
	| composedMessage layout textWidth textHeight listHeight wrapper listWidth index pad |

	composedMessage := self message value asComposedText.
	wrapper := self builder componentAt: #messageArea.
	layout := wrapper layout.
	textWidth := composedMessage width.
	textWidth &gt; layout width
		ifTrue: [ textWidth := layout width.
			composedMessage compositionWidth: textWidth - 20 ].
	textHeight := composedMessage height.
	layout right: layout left + textWidth.
	layout bottom: layout top + textHeight.
	wrapper layout: layout.
	wrapper := self builder componentAt: #listWidget.
	layout := wrapper layout.
	self list list size &lt;= 10
		ifTrue: [ wrapper decorator noVerticalScrollBar ].
	listWidth := wrapper layout right - wrapper layout left.
	index := 0.
	pad := layout bottom - layout top.
	self list list detect: [ :entry | 
		index := index + 1.
		( wrapper widget displayStringAt: index ) asComposedText width &gt; listWidth ]
		ifNone: [ wrapper decorator noHorizontalScrollBar.
			pad := 0 ].

	listHeight := ( wrapper widget displayStringAt: index ) asComposedText height * 
		( self list list size min: 10 ) .
	layout bottom: layout top + listHeight + pad.
	wrapper layout: layout.
	( self builder componentAt: #okButton ) moveBy: 0@( textHeight + listHeight ).
	( self builder componentAt: #cancelButton ) moveBy: 0@( textHeight + listHeight )</body>
</methods>

<methods>
<class-id>UI.CommonListChooser</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	"Private"

	super initialize.
	list := SelectionInList new.
	self title: ''.
	self multipleSelect: false.
	message := '' asValue.
	self printSelector: nil.</body>
</methods>

<methods>
<class-id>UI.CommonListChooser</class-id> <category>accessing</category>

<body package="xDoc" selector="initialSelection">initialSelection
	"Accessor for the initial selection"

	^initialSelection</body>

<body package="xDoc" selector="initialSelection:">initialSelection: aListItem
	"Assign the initial selection"

	initialSelection := aListItem</body>

<body package="xDoc" selector="list">list
	"Accessor for the list of items"

	^list</body>

<body package="xDoc" selector="list:">list: aList
	"Assignment for the list of item to be displayed"

	list := aList</body>

<body package="xDoc" selector="message">message
	"Returns the message to be displayed on the list dialog"

	^message</body>

<body package="xDoc" selector="message:">message: aMessage
	"Assigns the message string to be displayed on the list dialog"

	message value: aMessage</body>

<body package="xDoc" selector="multipleSelect">multipleSelect
	"A boolean whether multiple selections are allowed"

	^multipleSelect</body>

<body package="xDoc" selector="multipleSelect:">multipleSelect: aBoolean
	"Assign whether multiple selections are allowed"

	multipleSelect := aBoolean</body>

<body package="xDoc" selector="printSelector">printSelector
	"Returns the symbol of the selector used to obtain the display string for the SequenceView.
	If nil, then the SequenceView default will be used"

	^printSelector</body>

<body package="xDoc" selector="printSelector:">printSelector: aSymbol
	"Assign the symbol of the selector used to obtain the display string for the SequenceView.
	If nil, then the SequenceView default will be used"

	printSelector := aSymbol</body>

<body package="xDoc" selector="title">title
	"Returns the string to be displayed in the dialog window's title bar."

	^title</body>

<body package="xDoc" selector="title:">title: aString
	"Returns the string to be displayed in the dialog window's title bar."

	title := aString</body>
</methods>

<methods>
<class-id>UI.CommonListChooser</class-id> <category>actions</category>

<body package="xDoc" selector="open">open
	"Open the dialog"
	| spec |

	self builder source: self.
	spec := self class interfaceSpecFor: #windowSpec.
	self multipleSelect
		ifTrue: [ 
			self list:( MultiSelectionInList with: self list ).
			spec := self class interfaceSpecFor: #windowSpecMultipleSelect ]
		ifFalse: [ 
			self list: ( SelectionInList with: self list ).
			spec := self class interfaceSpecFor: #windowSpec ].
	self allButOpenFrom:spec.
	( self builder componentAt: #listWidget ) widget displayStringSelector: self printSelector.
	self adjustLayout.
 	self builder window label: self title.
	( self builder componentAt: #listWidget ) widget 
		controller setDispatcher: (UIDispatcher new doubleClick: 
		[ ( self list selection  = 0 ) ifFalse: [ accept value: true ] ] ).
	( self list list includes: self initialSelection )
		ifTrue: [ self list selection: self initialSelection ].
	"kludgy fix, must move list box after open or it defaults to wrong look policy"
	self postOpenBlock: [  :dialog :uiBuilder | | layout | 
		layout := ( uiBuilder componentAt: #messageArea ) layout.
		(uiBuilder componentAt: #listWidget) moveBy: 0@( layout bottom - layout top) ].
	self builder openDialogWithExtent: self builder window width @ 
		( ( self builder componentAt: #okButton) layout bottom + 15 ).
	( self accept value )
		ifFalse: [ ^nil ]
		ifTrue: [ self multipleSelect
			ifTrue: [ ^self list selections ]
			ifFalse:[ ^self list selection ] ]</body>
</methods>


<methods>
<class-id>StCAD.StDoc.EditorDialog class</class-id> <category>interface specs</category>

<body package="xDoc" selector="readOnlyWindowSpec">readOnlyWindowSpec
	"UIPainter new openOnClass: self andSelector: #readOnlyWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'new file' 
			#bounds: #(#{Graphics.Rectangle} 384 288 1024 768 ) ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 0 1 ) 
					#name: #editorID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.Editor} 
					#minorKey: #readOnlyWindowSpec 
					#clientKey: #editor ) ) ) )</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'new file' 
			#bounds: #(#{Graphics.Rectangle} 384 288 1024 768 ) 
			#flags: 4 
			#menu: #menuBar ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 0 1 ) 
					#name: #editorID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.Editor} 
					#minorKey: #windowSpec 
					#clientKey: #editor ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.StDoc.EditorDialog class</class-id> <category>interface opening</category>

<body package="xDoc" selector="openOn:readOnly:label:">openOn: text readOnly: readOnly label: labelString 
	^super new
		text: text
		readOnly: readOnly
		label: labelString</body>
</methods>

<methods>
<class-id>StCAD.StDoc.EditorDialog class</class-id> <category>resources</category>

<body package="xDoc" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#value: #menuExplain ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File        ' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#value: #menuFileNew ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#value: #menuFileOpen ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#value: #menuFileSaveAs ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Normal        ' 
				#value: #menuNormal ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Heading' 
				#value: #menuHeading ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Large' 
				#value: #menuLarge ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Small        ' 
				#value: #menuSmall ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Bold' 
				#value: #menuBold ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Italic' 
				#value: #menuItalic ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Underline        ' 
				#value: #menuUnderline 
				#labelImage: #(#{UI.ResourceRetriever} #{Tools.ToolbarIconLibrary} #exploreOff ) 
				#helpText: 'testing' ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Courier' 
				#value: #menuCourier ) ) #(2 1 3 3 1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.StDoc.EditorDialog</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	super initialize.
	editor := StCAD.StDoc.Editor new</body>
</methods>

<methods>
<class-id>StCAD.StDoc.EditorDialog</class-id> <category>interface opening</category>

<body package="xDoc" selector="filename:readOnly:label:">filename: aFilename readOnly: readOnly label: labelString 
	| spec |
	spec := readOnly
				ifTrue: [#readOnlyWindowSpec]
				ifFalse: [#windowSpec].
	spec := self class interfaceSpecFor: spec.
	self allButOpenFrom: spec.
	self loadFile: aFilename.
	self builder window label: labelString.
	self builder openDialog</body>

<body package="xDoc" selector="text:readOnly:label:">text: text readOnly: readOnly label: labelString 
	| spec |
	self textHolder: text asText asValue.
	spec := readOnly
				ifTrue: [#readOnlyWindowSpec]
				ifFalse: [#windowSpec].
	spec := self class interfaceSpecFor: spec.
	self allButOpenFrom: spec.
	self builder window label: labelString.
	self builder openDialog</body>
</methods>

<methods>
<class-id>StCAD.StDoc.EditorDialog</class-id> <category>accessing</category>

<body package="xDoc" selector="editor">editor
	^editor</body>
</methods>

<methods>
<class-id>StCAD.StDoc.EditorDialog</class-id> <category>private</category>

<body package="xDoc" selector="doesNotUnderstand:">doesNotUnderstand: aMessage 
	^editor perform: aMessage selector withArguments: aMessage arguments</body>
</methods>


<methods>
<class-id>UI.CommonMessageDialog class</class-id> <category>As yet unclassified</category>

<body package="xDoc" selector="buttonLabelList">buttonLabelList
	"Private - Initialize a dictionary that associates a user supplied symbol with the label value"

	buttonLabelList isNil
		ifTrue:[
			buttonLabelList := Dictionary new.
			buttonLabelList at: #ok put: #('OK');
				at: #okCancel put: #('OK' 'Cancel');
				at: #yesNo put: #('Yes' 'No');
				at: #retryCancel put: #('Retry' 'Cancel');
				at: #yesNoCancel put: #('Yes' 'No' 'Cancel');
				at: #abortRetryIgnore put: #('Abort' 'Retry' 'Ignore')].
		^buttonLabelList</body>

<body package="xDoc" selector="buttonValueList">buttonValueList
	"Private - list of possible return values for button action"

	^#(#(true) #(true false) #(true false nil)).</body>

<body package="xDoc" selector="criticalImage">criticalImage
	"UIMaskEditor new openOnClass: self andSelector: #criticalImage"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 2 bitsPerPixel: 2 palette: (MappedPalette withColors: ((Array new: 3) at: 1 put: ColorValue red; at: 2 put: (ColorValue scaledRed: 4112 scaledGreen: 4112 scaledBlue: 4112); at: 3 put: ColorValue white; yourself)) usingBits: (ByteArray fromPackedString: '****@@*******(@@@B*****(@@@@@*****@@@@@@**** @@@@@@***(@@@@@@@***@@@@@@@@** @B@@@H@@**@@*@@B(@A* @J*@@*(@A*@@J*@J*@@F(@@J*B* @@V@@@J**(@@@X@@@J**@@@A @@@J* @@@E@@@@**@@@@T@@@J**@@@AP@@B***@@@E @@*(J*@@AV@@J*@J*@@EX@B* @J*@@V(@B(@@J @EZ @B@@@H@@U* @@@@@@@EZ* @@@@@@AU** @@@@@@UZ** @@@@@EV*** @@@@AU****$@@@AUZ****%P@EUV*****)UUUV*******%UZ*** @a'))</body>

<body package="xDoc" selector="criticalMask">criticalMask
	"UIMaskEditor new openOnClass: self andSelector: #criticalMask"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 1 bitsPerPixel: 1 palette: CoveragePalette monoMaskPalette usingBits: #[0 15 192 0 0 127 248 0 1 255 254 0 3 255 255 0 7 255 255 128 15 255 255 192 31 255 255 224 63 255 255 240 63 255 255 248 127 255 255 252 127 255 255 252 127 255 255 254 255 255 255 254 255 255 255 254 255 255 255 255 255 255 255 255 255 255 255 255 255 255 255 255 127 255 255 255 127 255 255 255 127 255 255 254 63 255 255 254 63 255 255 254 31 255 255 252 15 255 255 252 7 255 255 248 3 255 255 240 1 255 255 224 0 255 255 192 0 127 255 128 0 31 254 0 0 3 240 0])</body>

<body package="xDoc" selector="escapeIsCancelList">escapeIsCancelList
	"Private - A list of button styles which equates the escape key with cancel"

	^#(#yesNoCancel #okCancel #retryCancel)</body>

<body package="xDoc" selector="iconStyleList">iconStyleList
	"Private - Initialize a dictionary that associates a icon symbol to the method which returns the image"

	iconStyleList isNil
		ifTrue:[
			iconStyleList := Dictionary new.
			iconStyleList at: #information put: #informationIcon;
				at: #critical put: #criticalIcon;
				at: #warning put: #warningIcon;
				at: #question put: #questionIcon].
		^iconStyleList</body>

<body package="xDoc" selector="informationImage">informationImage
	"UIMaskEditor new openOnClass: self andSelector: #informationImage"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 2 bitsPerPixel: 2 palette: (MappedPalette withColors: ((Array new: 4) at: 1 put: ColorValue black; at: 2 put: (ColorValue scaledRed: 4112 scaledGreen: 4112 scaledBlue: 4112); at: 3 put: ColorValue white; at: 4 put: (ColorValue scaledRed: 0 scaledGreen: 0 scaledBlue: 4112); yourself)) usingBits: (ByteArray fromPackedString: '****UV*******)V*%Z*****)Z***V*****Z*/:*"****&amp;*+?:*"***)**/?**"***Z**/:**"**&amp;*******"**Z**??***J*&amp;**+?&gt;***F*Z***?:**(Z)***+?***!Z&amp;***/&gt;***E*Z***?:**(V*Z**+?***EZ)**+??:*(U*)**/??**EZ*(******!U**(*****(UZ**(*****EV***(J***AU****)@*(AUZ****)T*EUV******R(UV*******"!Z********"E********* V*********!Z*********%**********&amp;************************* @a'))</body>

<body package="xDoc" selector="informationMask">informationMask
	"UIMaskEditor new openOnClass: self andSelector: #informationMask"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 1 bitsPerPixel: 1 palette: CoveragePalette monoMaskPalette usingBits: #[0 15 128 0 0 127 240 0 1 255 252 0 3 255 254 0 7 255 255 0 15 255 255 128 31 255 255 192 63 255 255 224 63 255 255 224 127 255 255 248 127 255 255 248 127 255 255 252 127 255 255 252 127 255 255 252 63 255 255 252 63 255 255 252 31 255 255 248 15 255 255 248 7 255 255 240 3 255 255 224 1 255 255 192 0 255 255 128 0 127 255 0 0 31 252 0 0 7 224 0 0 3 224 0 0 1 224 0 0 0 224 0 0 0 96 0 0 0 32 0 0 0 0 0 0 0 0 0])</body>

<body package="xDoc" selector="initialize">initialize
	"CommonMessageDialog initialize"
	self buttonLabelList.
	self buttonValueList.
	self iconStyleList</body>

<body package="xDoc" selector="open:message:title:">open: iconSymbol message: aMessageString title: aTitleString
	| inst |
	inst := self new.
	inst message: aMessageString.
	inst iconStyle: iconSymbol.
	^inst open</body>

<body package="xDoc" selector="openCritical:">openCritical: aMessage
	^self 
		open: #critical
		message: aMessage
		title: 'Critical Warning !'</body>

<body package="xDoc" selector="openInformation:">openInformation: aMessage
	^self 
		open: #information
		message: aMessage
		title: 'Information'</body>

<body package="xDoc" selector="openQuestion:">openQuestion: aMessage
	^self 
		open: #question
		message: aMessage
		title: 'Question'</body>

<body package="xDoc" selector="openWarning:">openWarning: aMessage
	^self 
		open: #warning
		message: aMessage
		title: 'Warning !'</body>

<body package="xDoc" selector="questionImage">questionImage
	"UIMaskEditor new openOnClass: self andSelector: #questionImage"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 2 bitsPerPixel: 2 palette: (MappedPalette withColors: ((Array new: 4) at: 1 put: ColorValue black; at: 2 put: (ColorValue scaledRed: 4112 scaledGreen: 4112 scaledBlue: 4112); at: 3 put: ColorValue white; at: 4 put: (ColorValue scaledRed: 0 scaledGreen: 0 scaledBlue: 4112); yourself)) usingBits: (ByteArray fromPackedString: '****UV*******)V*%Z*****)Z***V*****Z****"****&amp;*+?:*"***)**:/:*"***Z*/*/:*"**&amp;**?:?**"**Z*+?+&gt;**J*&amp;**+:?***F*Z***/:**(Z)****&gt;***!Z&amp;***/****E*Z***&gt;***(V*Z*******EZ)***/***(U*)**+?***EZ*(**/&gt;**!U**(**/**(UZ**(*****EV***(J***AU****)@*(AUZ****)T*EUV******R(UV*******"!Z********"E********* V*********!Z*********%**********&amp;************************* @a'))</body>

<body package="xDoc" selector="questionMask">questionMask
	"UIMaskEditor new openOnClass: self andSelector: #questionMask"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 1 bitsPerPixel: 1 palette: CoveragePalette monoMaskPalette usingBits: #[0 15 128 0 0 127 240 0 1 255 252 0 3 255 254 0 7 255 255 0 15 255 255 128 31 255 255 192 63 255 255 224 63 255 255 224 127 255 255 248 127 255 255 248 127 255 255 252 127 255 255 252 127 255 255 252 63 255 255 252 63 255 255 252 31 255 255 248 15 255 255 248 7 255 255 240 3 255 255 224 1 255 255 192 0 255 255 128 0 127 255 0 0 31 252 0 0 7 224 0 0 3 224 0 0 1 224 0 0 0 224 0 0 0 96 0 0 0 32 0 0 0 0 0 0 0 0 0])</body>

<body package="xDoc" selector="warningImage">warningImage
	"UIMaskEditor new openOnClass: self andSelector: #warningImage"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 2 bitsPerPixel: 2 palette: (MappedPalette withColors: ((Array new: 4) at: 1 put: ColorValue black; at: 2 put: ColorValue yellow; at: 3 put: ColorValue white; at: 4 put: (ColorValue scaledRed: 4112 scaledGreen: 4112 scaledBlue: 4112); yourself)) usingBits: (ByteArray fromPackedString: '**** J********(UJ********EUJ*******(UT********EUT*******(UUR*******EUUR******(UUUJ******EUUUJ*****(UPET******ET@ET*****(UP@UR*****EU@AUR****(UT@EUJ****EUP@UUJ***(UU@AUT****EUU@UUT***(UUTAUUR***EUUPEUUR**(UUU@UUUJ**EUUUEUUUJ*(UUUTUUUT**EUUUUUUUT*(UUUUAUUUR*EUUUPAUUUS(UUUU@EUUUN!UUUUAUUUT&gt;EUUUUUUUUS:EUUUUUUUT?*@@@@@@@@O&gt;*?????????**????????: @a'))</body>

<body package="xDoc" selector="warningMask">warningMask
	"UIMaskEditor new openOnClass: self andSelector: #warningMask"

	&lt;resource: #image&gt;
	^CachedImage on: (Image extent: 32@32 depth: 1 bitsPerPixel: 1 palette: CoveragePalette monoMaskPalette usingBits: #[0 7 0 0 0 15 128 0 0 31 192 0 0 31 192 0 0 63 224 0 0 63 224 0 0 127 240 0 0 127 240 0 0 255 248 0 0 255 248 0 1 255 252 0 1 255 252 0 3 255 254 0 3 255 254 0 7 255 255 0 7 255 255 0 15 255 255 128 15 255 255 128 31 255 255 192 31 255 255 192 63 255 255 224 63 255 255 224 127 255 255 240 127 255 255 240 255 255 255 252 255 255 255 252 255 255 255 254 255 255 255 254 127 255 255 254 63 255 255 254 31 255 255 252 15 255 255 248])</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: '' 
			#min: #(#Point 211 112 ) 
			#max: #(#Point 211 112 ) 
			#bounds: #(#Rectangle 407 328 618 440 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#LabelSpec 
					#layout: #(#Point 38 7 ) 
					#name: #iconLabel 
					#hasCharacterOrientedLabel: false ) 
				#(#TextEditorSpec 
					#layout: #(#Rectangle 56 15 189 38 ) 
					#name: #messageArea 
					#flags: 4 
					#model: #message 
					#isReadOnly: true ) ) ) )</body>
</methods>


<methods>
<class-id>UI.CommonMessageDialog</class-id> <category>accessing</category>

<body package="xDoc" selector="button">button
	"return default button value"

	^button</body>

<body package="xDoc" selector="button:">button: aButton
	"Assign the default button to have focus.  Valid values are true, false and nil"

	button := aButton</body>

<body package="xDoc" selector="buttonStyle">buttonStyle
	"valid styles symbols are #ok, #okCancel, #yesNo, #yesNoCancel, #retryCancel, #abortRetryIgnore"

	^buttonStyle</body>

<body package="xDoc" selector="buttonStyle:">buttonStyle: aButtonStyle
	"valid styles symbols are #ok, #okCancel, #yesNo, #yesNoCancel, #retryCancel, #abortRetryIgnore"

	(self class escapeIsCancelList includes: aButtonStyle)
		ifTrue: [self escapeIsCancel: true]
		ifFalse: [self escapeIsCancel: false].
	buttonStyle := aButtonStyle</body>

<body package="xDoc" selector="criticalIcon">criticalIcon
	"Private"

	^OpaqueImage
		figure: self class criticalImage
		shape: self class criticalMask</body>

<body package="xDoc" selector="iconStyle">iconStyle
	"Returns one of the following symbols: #information, #warning, #question, #critical"

	^iconStyle</body>

<body package="xDoc" selector="iconStyle:">iconStyle: styleSymbol
	"valid symbols are #information, #warning, #question, #critical"

	iconStyle := styleSymbol.</body>

<body package="xDoc" selector="informationIcon">informationIcon
	"Private"

	^OpaqueImage
		figure: self class informationImage
		shape: self class informationMask</body>

<body package="xDoc" selector="message">message
	"The string to be displayed within the message box"

	^message</body>

<body package="xDoc" selector="message:">message: aString
	"The string to be displayed within the message box"

	message value: aString asString.</body>

<body package="xDoc" selector="questionIcon">questionIcon
	"Private"

	^OpaqueImage
		figure: self class questionImage
		shape: self class questionMask</body>

<body package="xDoc" selector="title">title
	"Returns the text to be displayed on the dialog windows title bar"

	^title</body>

<body package="xDoc" selector="title:">title: aString
	"Assigns the text string to be displayed on the dialog windows title bar"

	title := aString</body>

<body package="xDoc" selector="warningIcon">warningIcon
	"Private"

	^OpaqueImage
		figure: self class warningImage
		shape: self class warningMask</body>
</methods>

<methods>
<class-id>UI.CommonMessageDialog</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	"Private"

	super initialize.
	self title: ''.
	message := '' asValue.
	self button: 1.
	self escapeIsCancel: false.
	self iconStyle: #none</body>
</methods>

<methods>
<class-id>UI.CommonMessageDialog</class-id> <category>actions</category>

<body package="xDoc" selector="open">open
	"open method for MessageDialog, has new text placement"
	| result spec valueList labelList layout textHeight textWidth 
	windowWidth composedMessage defaultButton |

	self buttonStyle isNil
		ifTrue: [ labelList := self class buttonLabelList at: #ok ]
		ifFalse: [ labelList := self class buttonLabelList at: self buttonStyle ].
	valueList := self class buttonValueList at: labelList size.
	( self button &gt; valueList size ) ifTrue: [ self button: 1 ].
	defaultButton := valueList at: self button.
	result := ValueHolder new.
	spec := self class interfaceSpecFor: #windowSpec.
	self allButOpenFrom:spec.
	composedMessage := self message value asComposedText.
	layout := ( self builder componentAt: #messageArea ) layout.
	textWidth := composedMessage width + 20.
	textWidth &gt; ( Screen default bounds width  / 2 )
		ifTrue: [ textWidth := ( Screen default bounds right  / 2).
			composedMessage compositionWidth: textWidth ].
	textHeight :=composedMessage height + composedMessage lineGrid.
	self setInitialGap.
	self addGap: layout top + textHeight.
	self addLabels: labelList
		values: valueList
		default: defaultButton
		storeInto: result
		takeKeyboard: true
		equalize: true.
	self addGap: 10.
	windowWidth := textWidth + 20.
	self iconStyle = #none
		ifFalse: [ ( self builder componentAt: #iconLabel )
			label: ( self perform: (self class iconStyleList at: self iconStyle ) ).
			windowWidth := windowWidth + ( self builder componentAt: #iconLabel ) bounds right + 20.

					( windowWidth &lt; self builder window displayBox extent x ) 
						ifTrue: [ windowWidth := self builder window displayBox extent x.
							layout left: ( self builder componentAt: #iconLabel ) bounds right + 20 ]
						ifFalse:[ layout left: ( ( self builder componentAt: #iconLabel ) bounds right + 15 ) ] ]
		ifTrue:[ ( windowWidth &lt; self builder window displayBox extent x ) 
					ifTrue: [ windowWidth := self builder window displayBox extent x ].
				layout left: 15 ].

	layout right: layout left + textWidth.
	layout bottom: layout top + textHeight.
	( self builder componentAt: #messageArea ) layout: layout.
	self builder window label: self title.
	self builder openDialogWithExtent: windowWidth @ 
		self builder window displayBox extent y.
	
	cancel value
		ifTrue:[ ^( valueList at: ( labelList indexOf: 'Cancel' ) ) ]
		ifFalse:[ ^result value ]</body>
</methods>


<methods>
<class-id>UI.CommonPrompter class</class-id> <category>As yet unclassified</category>

<body package="xDoc" selector="emptySpec">emptySpec
"UIPainter new openOnClass: self andSelector: #emptySpec"

	&lt;resource: #canvas&gt;

	^#(#FullSpec #window: 
		#(#WindowSpec 
			#label: ' ' 
			#min: #(#Point 20 20 ) 
			#max: #(#Point 1280 1024 ) 
			#bounds: #(#Rectangle 486 611 754 650 ) 
			#isEventDriven: true ) 
		#component: #(#SpecCollection #collection: #() ) )</body>

<body package="xDoc" selector="openPrompter:">openPrompter: aString
	^self openPrompter: aString initialAnswer: ''</body>

<body package="xDoc" selector="openPrompter:initialAnswer:">openPrompter: aString initialAnswer: answer
	^self openPrompter: aString initialAnswer: answer title: ''</body>

<body package="xDoc" selector="openPrompter:initialAnswer:title:">openPrompter: aString initialAnswer: answer title: title
	| inst |
	inst := self new.
	inst message: aString.
	inst initialAnswer: answer.
	inst title: title.
	^inst open</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: '' 
			#min: #(#Point 220 114 ) 
			#max: #(#Point 220 114 ) 
			#bounds: #(#Rectangle 476 377 696 491 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#TextEditorSpec 
					#layout: #(#Rectangle 16 9 146 38 ) 
					#name: #messageArea 
					#flags: 4 
					#model: #message 
					#isReadOnly: true ) ) ) )</body>
</methods>


<methods>
<class-id>UI.CommonPrompter</class-id> <category>accessing</category>

<body package="xDoc" selector="initialAnswer">initialAnswer
	"Returns the string initially displayed in the text input widget"

	^initialAnswer</body>

<body package="xDoc" selector="initialAnswer:">initialAnswer: aString
	"Assign the string initially displayed in the text input widget"

	initialAnswer := aString</body>

<body package="xDoc" selector="message">message 
	"The string displayed in the message portion of the dialog"

	^message</body>

<body package="xDoc" selector="message:">message: aMessage
	"The string displayed in the message portion of the dialog"

	message value: aMessage</body>

<body package="xDoc" selector="title">title
	"Returns the string to be displayed in the window title bar"

	^title</body>

<body package="xDoc" selector="title:">title: aTitle
	"Assign the string to be displayed in the window title bar"

	title := aTitle</body>
</methods>

<methods>
<class-id>UI.CommonPrompter</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	"Private"

	super initialize.
	self title: ''.
	message := ''  asValue.
	self initialAnswer: ''.</body>
</methods>

<methods>
<class-id>UI.CommonPrompter</class-id> <category>actions</category>

<body package="xDoc" selector="open">open
	"open the dialog"
	| spec string textWidth textHeight composedMessage layout |

	string := ValueHolder with: self initialAnswer asString.
	spec := (self class interfaceSpecFor: #windowSpec).
	self allButOpenFrom:spec.

	composedMessage := self message value asComposedText.
	layout := (self builder componentAt: #messageArea) layout.
	textWidth := composedMessage width + 20.
	textWidth &gt; (Screen default bounds width  / 2)
		ifTrue: [ textWidth := (Screen default bounds right  / 2).
			composedMessage compositionWidth: textWidth ].
	textHeight :=composedMessage height.
	layout right &lt; ( layout left + textWidth + 20 )
		ifTrue: [ layout right: layout left + textWidth + 20 ].
	layout bottom: layout top + textHeight.
	(self builder componentAt: #messageArea) layout: layout.

	self setInitialGap.
	self addGap: 15.
	self addGap: textHeight + 10.
	self addTextLine: string.
	self addGap: 10.
	self addOK: [true].
	self addGap: 20.

	self preOpen.
	self builder window label: self title.
	self builder openDialogWithExtent: 
		( ( layout left + layout right ) max: self builder window extent x ) @ 
		self builder window displayBox extent y.

	^self accept value
		ifTrue: [string value]
		ifFalse: [nil].</body>
</methods>


<methods>
<class-id>StCAD.StDoc.Editor class</class-id> <category>interface specs</category>

<body package="xDoc" selector="noAdReadOnlyWindowSpec">noAdReadOnlyWindowSpec
	"UIPainter new openOnClass: self andSelector: #noAdReadOnlyWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: #titleBar 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 367 245 1007 725 ) 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 0 1 ) 
					#name: #textHolderID 
					#model: #textHolder 
					#tabable: true 
					#isReadOnly: true 
					#tabRequiresControl: true ) ) ) )</body>

<body package="xDoc" selector="readOnlyWindowSpec">readOnlyWindowSpec
	"UIPainter new openOnClass: self andSelector: #readOnlyWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: #titleBar 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 370 222 1010 702 ) 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 -36 1 ) 
					#name: #textHolderID 
					#model: #textHolder 
					#tabable: true 
					#isReadOnly: true 
					#tabRequiresControl: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -33 1 0 1.0 -1 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: #titleBar 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 384 288 1024 768 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 -36 1 ) 
					#name: #textHolderID 
					#model: #textHolder 
					#tabable: true 
					#menu: #textMenu 
					#isReadOnly: false 
					#tabRequiresControl: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -33 1 0 1.0 -1 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor class</class-id> <category>resources</category>

<body package="xDoc" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#value: #menuExplain ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File    ' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#value: #menuFileNew ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#value: #menuFileOpen ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#value: #menuFileSaveAs ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Normal    ' 
				#value: #menuNormal ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Heading' 
				#value: #menuHeading ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Large' 
				#value: #menuLarge ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Small    ' 
				#value: #menuSmall ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Bold' 
				#value: #menuBold ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Italic' 
				#value: #menuItalic ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Underline    ' 
				#value: #menuUnderline 
				#labelImage: #(#{UI.ResourceRetriever} #{Tools.ToolbarIconLibrary} #exploreOff ) 
				#helpText: 'testing' ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Courier' 
				#value: #menuCourier ) ) #(2 1 3 3 1 ) nil ) decodeAsLiteralArray</body>

<body package="xDoc" selector="textMenu">textMenu
	"MenuEditor new openOnClass: self andSelector: #textMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Find_with_dots 
					#defaultString: 'Find...' ) 
				#value: #find ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Replace_with_dots 
					#defaultString: 'Replace...' ) 
				#value: #replace ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Undo 
					#defaultString: 'Undo' ) 
				#value: #undo ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Copy 
					#defaultString: 'Copy' ) 
				#value: #copySelection ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Cut 
					#defaultString: 'Cut' ) 
				#value: #cut ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Paste 
					#defaultString: 'Paste' ) 
				#value: #paste ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Paste 
					#defaultString: 'Save As' ) 
				#value: #menuSaveAs ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Cancel' 
				#value: #cancel ) ) #(2 1 3 2 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor class</class-id> <category>interface opening</category>

<body package="xDoc" selector="openOn:readOnly:label:">openOn: text readOnly: readOnly label: labelString 
	^super new
		text: text
		readOnly: readOnly
		label: labelString</body>
</methods>


<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>initialize-release</category>

<body package="xDoc" selector="changeRequest">changeRequest
	^textEditorController textHasChanged
		ifTrue: [Dialog confirm: 'Discard changes?' for: builder window]
		ifFalse: [true]</body>

<body package="xDoc" selector="initialize">initialize
	super initialize.
	adButton := StCAD.StDoc.AdButton new.
	filename := ''</body>

<body package="xDoc" selector="postBuildWith:">postBuildWith: aBuilder 
	textEditorController := (aBuilder componentAt: #textHolderID) widget controller.
	(textEditorController isKindOf: TextEditorController)
		ifTrue: [textEditorController autoAccept: false]</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>ad</category>

<body package="xDoc" selector="adButton">adButton
	^adButton</body>

<body package="xDoc" selector="changeAdxxxBy32">changeAdxxxBy32
	adButton changeAdxxxBy32</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>binding</category>

<body package="xDoc" selector="labelFor:">labelFor: aKey 
	"Return an instance of a non-abstract subclass of CharacterArray, 
	that will be used as a label for a widget. Check the label registry 
	if no implementation has been provided."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application labelFor: aKey)]
				ifFalse: [ex pass]]</body>

<body package="xDoc" selector="visualFor:">visualFor: aKey 
	"Return an instance of any non-abstract subclass of 
	VisualComponent (in practice usually either ComposedText or 
	Image) for use as a label for a widget."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application visualFor: aKey)]
				ifFalse: [ex pass]]</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>accessing</category>

<body package="xDoc" selector="filename:">filename: string 
	filename := string</body>

<body package="xDoc" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	^menu</body>

<body package="xDoc" selector="textHolder">textHolder
	"This method was generated by UIDefiner. Any edits made here 
	may be lost whenever methods are automatically defined. The 
	initialization provided below may have been preempted by an 
	initialize method."

	^textHolder isNil
		ifTrue: [textHolder := Text new asValue]
		ifFalse: [textHolder]</body>

<body package="xDoc" selector="textHolder:">textHolder: aValueHolder 
	textHolder := aValueHolder</body>

<body package="xDoc" selector="titleBar">titleBar
	^'new file'</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>menu items</category>

<body package="xDoc" selector="loadFile:">loadFile: aFilename 
	| bos sdoc |
	self filename: aFilename asString.
	bos := BinaryObjectStorage onOldNoScan: aFilename asFilename readStream.
	[sdoc := bos contents at: 1]
		valueNowOrOnUnwindDo: [bos close].
	(sdoc notNil and: [sdoc isMemberOf: Text])
		ifTrue: 
			[self textHolder value: sdoc.
			builder window label: filename]
		ifFalse: [Dialog warn: 'Error reading a Smalltalk document from file.']</body>

<body package="xDoc" selector="menuBold">menuBold
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#bold)
		removeEmphasis: #()
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuCourier">menuCourier
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#CODE)
		removeEmphasis: #()
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuExplain">menuExplain
	| labelString text stop block start |
	labelString := 'Explain Editor          ' , StCAD.StDoc.AdData adTitle title.
	text := #'CAD: Copyright (C) 2001-2004, Aik-Siong Koh, All Rights Reserved.

Text Editor Basics:
Word wrap is always on.
To select entire string, click before the first or after the last character.
To select line without carrage return, click before the beginning or after the end of line.
To select line with carrage return, drag before the beginning of line to beginning of next line.
To select a word, double on the word.
To undo last change, ctrl-z or RightClick/Undo.
To copy, make selection, ctrl-c or RightClick/Copy.
To cut, make selection, ctrl-x or RightClick/Cut.
To paste, position cursor or make selection, ctrl-v or RightClick/Paste to paste last copy or cut at cursor or over selection. Press shift also to select any of last four copies or cuts to paste.
To search a string, ctrl-shift-L or RightClick/Find..., the last copy or cut string is in the dialog. Search is always case sensitive.
To search again, ctrl-L.
To search selection again, make selection then ctrl-L.
To replace a string, ctrl-shift-r or RightClick/Replace..., the last copy or cut string is in the dialog. Search is always case sensitive.
To replace again, ctrl-r.
To replace a selection repeatedly, select the string to be replaced, type in new string, ctrl-r to change the next occurence.
To bracket string with matching parentheses, select string to be bracketed, press ESC then ( to produce matching parentheses at both ends.
To select string within matching parentheses, click just inside the open or close parentheses.
To remove matching parentheses, select the string inside the parentheses, press ESC then ( to remove matching parentheses at both ends.
The same procedures apply for matching '' or " or { or [ or &lt;.
'.
	text := text asText.
	stop := 1.
	block := 
			[:string :emphasis | 
			start := text findString: string startingAt: stop.
			stop := start + string size - 1.
			text
				emphasizeFrom: start
				to: stop
				with: emphasis].
	block value: 'Text Editor Basics:' value: #(#bold #large).
	self class
		openOn: text
		readOnly: true
		label: labelString</body>

<body package="xDoc" selector="menuFileExit">menuFileExit
	self closeRequest</body>

<body package="xDoc" selector="menuFileNew">menuFileNew
	self changeRequest ifFalse: [^self].
	self textHolder value: Text new.
	self filename: ''.
	builder window label: filename</body>

<body package="xDoc" selector="menuFileOpen">menuFileOpen
	| titleString filterArray filenameString newName prompt originalDir newDir |
	self changeRequest ifFalse: [^self].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Open StDocument'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.sdoc' description: '*.sdoc  (StDocument)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := ''.
			newName := CommonFileSelectionDialog
						openTitle: titleString
						filters: filterArray
						filename: filenameString
						mustExist: true]
		ifFalse: 
			[prompt := 'Enter filename to read StDocument.'.
			newName := ''.
			newName := (newName isNil or: [newName isEmpty])
						ifTrue: [Dialog requestFileName: prompt default: '*.sdoc']
						ifFalse: 
							[originalDir := Filename currentDirectory directory.
							newDir := newName asFilename directory.
							newDir beCurrentDirectory.
							[Dialog requestFileName: prompt default: '*.sdoc']
								ensure: [originalDir beCurrentDirectory]]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: [self loadFile: newName]</body>

<body package="xDoc" selector="menuFileOpen1">menuFileOpen1
	| prompt newName |
	self changeRequest ifFalse: [^self].
	prompt := 'Enter filename to read a Smalltalk document.  Use wildcards (*.sdoc) to get list of relevant files.'.
	newName := Dialog requestFileName: prompt default: '*.sdoc'.
	newName isEmpty not ifTrue: [self loadFile: newName]</body>

<body package="xDoc" selector="menuFileSaveAs">menuFileSaveAs
	| titleString filterArray filenameTail newName bos prompt initName originalDir newDir |
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save StDocument'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.sdoc' description: '*.sdoc (StDocument)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.* (All)').
			filenameTail := (filename notNil and: [filename isEmpty not])
						ifTrue: [filename asFilename tail]
						ifFalse: [''].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameTail
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to save StDocument.' expandMacros.
			newName := (filename notNil and: [filename isEmpty not])
						ifTrue: 
							[initName := filename asFilename tail.
							originalDir := Filename currentDirectory directory.
							newDir := filename asFilename directory.
							newDir beCurrentDirectory.
							[Dialog requestFileName: prompt default: initName]
								ensure: [originalDir beCurrentDirectory]]
						ifFalse: [Dialog requestFileName: prompt default: '*.sdoc']].
	(newName notNil and: [newName isEmpty not and: [newName ~= filename or: [textEditorController textHasChanged]]])
		ifTrue: 
			[bos := BinaryObjectStorage onNew: newName asFilename writeStream.
			
			[textEditorController accept.
			bos nextPut: self textHolder value.
			self filename: newName.
			builder window label: filename]
				valueNowOrOnUnwindDo: [bos close]]</body>

<body package="xDoc" selector="menuHeading">menuHeading
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#bold #large)
		removeEmphasis: #()
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuItalic">menuItalic
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#italic)
		removeEmphasis: #()
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuLarge">menuLarge
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#large)
		removeEmphasis: #(#small)
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuNormal">menuNormal
	textEditorController deselect.
	textEditorController
		addEmphasis: #()
		removeEmphasis: #(#underline #bold #serif #italic #large #small #H1 #CODE)
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuNormal1">menuNormal1
	textEditorController deselect.
	textEditorController
		addEmphasis: #()
		removeEmphasis: #(#underline #bold #serif #italic #large #H1)
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuSaveAs">menuSaveAs
	self menuFileSaveAs</body>

<body package="xDoc" selector="menuSmall">menuSmall
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#small)
		removeEmphasis: #(#large)
		allowDuplicates: false.
	textEditorController select</body>

<body package="xDoc" selector="menuUnderline">menuUnderline
	textEditorController deselect.
	textEditorController
		addEmphasis: #(#underline)
		removeEmphasis: #()
		allowDuplicates: false.
	textEditorController select</body>
</methods>

<methods>
<class-id>StCAD.StDoc.Editor</class-id> <category>interface opening</category>

<body package="xDoc" selector="text:readOnly:label:">text: text readOnly: readOnly label: labelString 
	| selfWindow |
	self textHolder: text asText asValue.
	self openInterface: (readOnly
			ifTrue: [#readOnlyWindowSpec]
			ifFalse: [#windowSpec]).
	selfWindow := builder window.
	selfWindow label: labelString asString.
	^builder</body>
</methods>


<methods>
<class-id>UI.ParagraphEditor</class-id> <category>editing</category>

<body package="xDoc" selector="replaceAgainKey:">replaceAgainKey: aCharEvent 
	self replaceAgain</body>
</methods>

<methods>
<class-id>UI.ParagraphEditor</class-id> <category>StDoc</category>

<body package="xDoc" selector="addEmphasis:removeEmphasis:allowDuplicates:">addEmphasis: additions removeEmphasis: deletions allowDuplicates: bool 
	| t |
	self selectionStartIndex = self selectionStopIndex
		ifTrue: 
			["only change emphasisHere while typing"
			t := Text string: 'x' emphasis: emphasisHere.
			t
				addEmphasis: additions
				removeEmphasis: deletions
				allowDuplicates: bool.
			emphasisHere := t emphasisAt: 1]
		ifFalse: 
			[t := self selection.
			t
				addEmphasis: additions
				removeEmphasis: deletions
				allowDuplicates: bool.
			self replaceSelectionWith: t]</body>

<body package="xDoc" selector="findKey:">findKey: aCharEvent 
	"Shift+Find--open a dialog. Find--find again."

	^aCharEvent hasShift 
		ifTrue: [self findDialogKey: aCharEvent]
		ifFalse: [self findAgainKey: aCharEvent]</body>

<body package="xDoc" selector="replaceKey:">replaceKey: aCharEvent 
	"Replace--open a replace dialog. Shift+Replace--replace next occurrence."

	^aCharEvent hasShift ifTrue: [self replace] ifFalse: [self replaceAgain]</body>
</methods>


<methods>
<class-id>OS.PCFilename class</class-id> <category>StDoc</category>

<body package="xDoc" selector="volumeSeparator">volumeSeparator
	^':'</body>
</methods>


<methods>
<class-id>Core.String</class-id> <category>StDoc</category>

<body package="xDoc" selector="cleanSourceFromSelf">cleanSourceFromSelf
	"Return a version of aString which has a cr line-end convention imposed upon it. 
	If the stream actually contains lf, cr-lf or (worse) lf-cr line-ends, replace each 
	single occurrence of a line-end with a single cr. This is to help alleviate problems 
	caused by moving source files between machines with different line-end conventions."

	| lf cr cleanStream prev |
	cleanStream := (String new: self size) writeStream.
	lf := Character lf.
	cr := Character cr.
	prev := nil.
	1 to: self size
		do: 
			[:i | 
			| ch |
			ch := self at: i.
			lf == ch 
				ifTrue: 
					[cr == prev 
						ifTrue: [prev := nil]
						ifFalse: 
							[cleanStream nextPut: cr.
							prev := lf]]
				ifFalse: 
					[cr == ch 
						ifTrue: 
							[lf == prev ifTrue: [prev := nil] ifFalse: [prev := cleanStream nextPut: ch]]
						ifFalse: [prev := cleanStream nextPut: ch]]].
	^cleanStream contents</body>

<body package="xDoc" selector="replaceCRandTabWithMacros">replaceCRandTabWithMacros
	| input output cr tab char |
	input := self readStream.
	output := (String new: 256) writeStream.
	cr := Character cr.
	tab := Character tab.
	[input atEnd]
		whileFalse: 
			[char := input next.
			char = cr
				ifTrue: [output nextPutAll: '&lt;n&gt;']
				ifFalse: [char = tab
						ifTrue: [output nextPutAll: '&lt;t&gt;']
						ifFalse: [output nextPut: char]]].
	^output contents</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdButton class</class-id> <category>interface specs</category>

<body package="xDoc" selector="centeredWindowSpec">centeredWindowSpec
	"UIPainter new openOnClass: self andSelector: #centeredWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Unlabeled Canvas' 
			#min: #(#{Core.Point} 575 34 ) 
			#max: #(#{Core.Point} 575 34 ) 
			#bounds: #(#{Graphics.Rectangle} 363 384 938 418 ) ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 -4 0 0.5 0 ) 
					#name: #adxxxBy32ID 
					#flags: 0 
					#model: #visitWebSite 
					#helpText: 'Click to Visit Web Site' 
					#label: #adxxxBy32 
					#hasCharacterOrientedLabel: false ) ) ) )</body>

<body package="xDoc" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Unlabeled Canvas' 
			#min: #(#{Core.Point} 426 32 ) 
			#max: #(#{Core.Point} 426 32 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 938 416 ) ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Core.Point} -4 -4 ) 
					#name: #adxxxBy32ID 
					#flags: 0 
					#model: #visitWebSite 
					#helpText: 'Click to Visit Web Site' 
					#label: #adxxxBy32 
					#hasCharacterOrientedLabel: false ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdButton class</class-id> <category>accessing</category>

<body package="xDoc" selector="adxxxBy32">adxxxBy32
	"This is used during canvas editing only. 
	It is not used by the application."

	^StCAD.StDoc.AdData adxxxBy32 image</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdButton</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	super initialize.
	adImage := StCAD.StDoc.AdData adxxxBy32</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdButton</class-id> <category>accessing</category>

<body package="xDoc" selector="adImage">adImage
	^adImage</body>

<body package="xDoc" selector="adImage:">adImage: image 
	adImage := image</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdButton</class-id> <category>ad</category>

<body package="xDoc" selector="adxxxBy32">adxxxBy32
	^adImage image</body>

<body package="xDoc" selector="changeAdxxxBy32">changeAdxxxBy32
	
	[self adImage: StCAD.StDoc.AdData adxxxBy32.
	(self builder componentAt: #adxxxBy32ID) label: self adxxxBy32] 
			on: Error
			do: [:ex | ex return]</body>

<body package="xDoc" selector="changeAdxxxBy32For:">changeAdxxxBy32For: companyString 
	self adImage: (StCAD.StDoc.AdData adxxxBy32For: companyString).
	(self builder componentAt: #adxxxBy32ID)
		label: self adxxxBy32</body>

<body package="xDoc" selector="visitWebSite">visitWebSite
	| string app appWindow browsers browser commandLine |
	(adImage isNil or: [adImage http isNil or: [adImage http isEmpty]]) 
		ifTrue: [^self].
	OSHandle currentOS == #win32 
		ifTrue: 
			[commandLine := ('* nt *' match: OSHandle currentPlatformID) 
						ifTrue: ['cmd /x /c start "" "&lt;1s&gt;"']
						ifFalse: ['start "&lt;1s&gt;"'].
			Win32SystemSupport CreateDetachedProcess: nil
				arguments: (commandLine expandMacrosWith: adImage http)].
	OSHandle currentOS == #unix 
		ifTrue: 
			[browsers := Array 
						with: '/usr/lib/netscape/netscape-navigator'
						with: '/usr/lib/netscape/netscape-communicator'
						with: '/opt/netscape/netscape'.
			browser := browsers detect: [:b | b asFilename definitelyExists]
						ifNone: nil.
			browser notNil 
				ifTrue: 
					[commandLine := '&lt;1s&gt; -remote openURL\("&lt;2s&gt;"\)' expandMacrosWith: browser
								with: adImage http.
					(UnixProcess cshOne: commandLine) isEmpty not 
						ifTrue: 
							[commandLine := '&lt;1s&gt; "&lt;2s&gt;"' expandMacrosWith: browser with: adImage http.
							UnixProcess forkJob: 'csh'
								arguments: (Array with: '-fecb' with: commandLine)]]
				ifFalse: 
					[browsers := Array with: '/usr/bin/mozilla'.
					browser := browsers detect: [:b | b asFilename definitelyExists]
								ifNone: nil.
					browser notNil 
						ifTrue: 
							[commandLine := '&lt;1s&gt; "&lt;2s&gt;"' expandMacrosWith: browser with: adImage http.
							(UnixProcess cshOne: commandLine) isEmpty not 
								ifTrue: 
									[commandLine := '&lt;1s&gt; "&lt;2s&gt;"' expandMacrosWith: browser with: adImage http.
									UnixProcess forkJob: 'csh'
										arguments: (Array with: '-fecb' with: commandLine)]]]].
	string := 'If your Web Browser does not automatically open to&lt;n&gt;&lt;1s&gt;&lt;n&gt;copy and paste the web address into your Web Browser manually.' 
				expandMacrosWith: adImage http.
	app := StCAD.StDoc.Editor new.
	app textHolder: string asText asValue.
	app allButOpenInterface: #noAdReadOnlyWindowSpec.
	app builder openWithExtent: string asComposedText extent + (50 @ 20).
	appWindow := app builder window.
	appWindow label: 'Starting Web Browser'.
	app postOpenWith: builder.
	
	[(Delay forSeconds: 20) wait.
	app closeRequest] 
			forkAt: Processor userBackgroundPriority</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdButton</class-id> <category>binding</category>

<body package="xDoc" selector="labelFor:">labelFor: aKey 
	"Return an instance of a non-abstract subclass of CharacterArray, 
	that will be used as a label for a widget. Check the label registry 
	if no implementation has been provided."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application labelFor: aKey)]
				ifFalse: [ex pass]]</body>

<body package="xDoc" selector="visualFor:">visualFor: aKey 
	"Return an instance of any non-abstract subclass of 
	VisualComponent (in practice usually either ComposedText or 
	Image) for use as a label for a widget."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application visualFor: aKey)]
				ifFalse: [ex pass]]</body>
</methods>


<methods>
<class-id>UI.CommonFileSelectionDialog class</class-id> <category>interface opening</category>

<body package="xDoc" selector="labels">labels

	^OrderedCollection withAll: #( #fileLabel
		#fileTypeLabel
		#filenameLabel
		#volumeLabel
		#DirectoryLabel
		#acceptButton
		#cancelButton )</body>

<body package="xDoc" selector="openFile">openFile
	| inst |
	inst := self new.
	inst addCommonFilter.
	^inst open</body>

<body package="xDoc" selector="openFileWithFilter:">openFileWithFilter: filterArray
	| inst |
	inst := self new.
	inst addFilters: filterArray.
	^inst open</body>

<body package="xDoc" selector="openFileWithFilter:filename:">openFileWithFilter: filterArray filename: string 
	"
	| filterArray string | 
	filterArray := OrderedCollection new. 
	filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm (assembly)'). 
	filterArray add: (CommonFileFilter filter: '*.*' description: '*.* (all)'). 
	string := 'Assembly1.asm'. 
	CommonFileSelectionDialog openFileWithFilter: filterArray filename: string 
	"

	| inst |
	inst := self new.
	inst addFilters: filterArray.
	inst fileName: string.
	inst fileMustExist: true.
	^inst open</body>

<body package="xDoc" selector="openTitle:filters:filename:mustExist:">openTitle: titleString filters: filterArray filename: filenameString mustExist: mustExist 
	"
	| titleString filterArray filenameString | 
	titleString := 'Open an Assembly'. 
	filterArray := OrderedCollection new. 
	filterArray add: (CommonFileFilter filter: '*.asm' description: 
	'*.asm (assembly)'). 
	filterArray add: (CommonFileFilter filter: '*.*' description: '*.* 
	(all)'). 
	filenameString := 'Assembly1.asm'. 
	CommonFileSelectionDialog openTitle: titleString filters: 
	filterArray filename: filenameString mustExist: true 
	"

	| inst |
	inst := self new.
	inst title: titleString.
	inst addFilters: filterArray.
	inst fileName: filenameString.
	inst fileMustExist: true.
	^inst open</body>

<body package="xDoc" selector="saveFile">saveFile
	| inst |
	inst := self new.
	inst addCommonFilter.
	^inst save</body>

<body package="xDoc" selector="saveFileWithFilter:">saveFileWithFilter: filterArray
	| inst |
	inst := self new.
	inst addFilters: filterArray.
	^inst save</body>

<body package="xDoc" selector="saveFileWithFilter:filename:">saveFileWithFilter: filterArray filename: string 
	"
	| filterArray string | 
	filterArray := OrderedCollection new. 
	filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm (assembly)'). 
	filterArray add: (CommonFileFilter filter: '*.*' description: '*.* (all)'). 
	string := 'Assembly1.asm'. 
	CommonFileSelectionDialog saveFileWithFilter: filterArray filename: string 
	"

	| inst |
	inst := self new.
	inst addFilters: filterArray.
	inst fileName: string.
	inst promptForOverwrite: true.
	^inst save</body>

<body package="xDoc" selector="saveTitle:filters:filename:promptOverwrite:">saveTitle: titleString filters: filterArray filename: filenameString promptOverwrite: promptOverwrite 
	"
	| titleString filterArray filenameString | 
	titleString := 'Open an Assembly'. 
	filterArray := OrderedCollection new. 
	filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm (assembly)'). 
	filterArray add: (CommonFileFilter filter: '*.*' description: '*.* (all)'). 
	filenameString := 'Assembly1.asm'. 
	CommonFileSelectionDialog saveTitle: titleString filters: filterArray filename: filenameString promptOverwrite: true 
	"

	| inst |
	inst := self new.
	inst title: titleString.
	inst addFilters: filterArray.
	inst fileName: filenameString.
	inst promptForOverwrite: true.
	^inst save</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog class</class-id> <category>interface specs</category>

<body package="xDoc" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: '' 
			#min: #(#{Core.Point} 612 450 ) 
			#max: #(#{Core.Point} 612 450 ) 
			#bounds: #(#{Graphics.Rectangle} 418 338 1030 788 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 69 363 ) 
					#name: #filenameLabel 
					#label: 'Filename:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 347 23 ) 
					#name: #fileTypeLabel 
					#label: 'File Type:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 56 ) 
					#name: #DirectoryLabel 
					#label: 'Directory:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 23 ) 
					#name: #volumeLabel 
					#label: 'Drive:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 78 56 ) 
					#name: #directoryLabel ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 136 355 508 384 ) 
					#name: #fileName 
					#model: #fileName 
					#tabable: true ) 
				#(#{UI.SequenceViewSpec} 
					#layout: #(#{Graphics.Rectangle} 266 83 595 337 ) 
					#name: #fileNamesList 
					#flags: 15 
					#model: #fileNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#{UI.SequenceViewSpec} 
					#layout: #(#{Graphics.Rectangle} 16 83 244 337 ) 
					#name: #directoryNamesWidget 
					#flags: 15 
					#model: #directoryNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#{UI.ComboBoxSpec} 
					#layout: #(#{Graphics.Rectangle} 415 15 595 44 ) 
					#model: #filter 
					#type: #object 
					#comboList: #filters 
					#readSelector: 
					#stringToFilter: 
					#printSelector: 
					#filterToString: ) 
				#(#{UI.ComboBoxSpec} 
					#layout: #(#{Graphics.Rectangle} 64 15 244 44 ) 
					#name: #volumeNamesWidget 
					#model: #volumeName 
					#comboList: #volumeNames ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 167 402 264 435 ) 
					#name: #acceptButton 
					#model: #okPressed 
					#label: 'OK' 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 343 402 438 435 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) ) ) )</body>

<body package="xDoc" selector="windowSpec1">windowSpec1
	"UIPainter new openOnClass: self andSelector: #windowSpec1"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: '' 
			#min: #(#Point 381 256 ) 
			#max: #(#Point 381 256 ) 
			#bounds: #(#Rectangle 102 122 483 378 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#LabelSpec 
					#layout: #(#Point 5 -2 ) 
					#name: #filenameLabel 
					#label: 'Filename:' ) 
				#(#LabelSpec 
					#layout: #(#Point 7 177 ) 
					#name: #fileTypeLabel 
					#label: 'File Type:' ) 
				#(#LabelSpec 
					#layout: #(#Point 188 46 ) 
					#name: #DirectoryLabel 
					#label: 'Directory:' ) 
				#(#LabelSpec 
					#layout: #(#Point 230 177 ) 
					#name: #volumeLabel 
					#label: 'Drive:' ) 
				#(#LabelSpec 
					#layout: #(#Point 7 46 ) 
					#name: #fileLabel 
					#label: 'File:' ) 
				#(#LabelSpec 
					#layout: #(#Point 249 43 ) 
					#name: #directoryLabel 
					#style: #small ) 
				#(#InputFieldSpec 
					#layout: #(#Rectangle 12 17 372 40 ) 
					#name: #fileName 
					#model: #fileName 
					#tabable: true ) 
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 9 65 179 177 ) 
					#name: #fileNamesList 
					#flags: 15 
					#model: #fileNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 196 65 372 177 ) 
					#name: #directoryNamesWidget 
					#flags: 15 
					#model: #directoryNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#ComboBoxSpec 
					#layout: #(#Rectangle 9 197 219 221 ) 
					#model: #filter 
					#type: #object 
					#comboList: #filters 
					#readSelector: 
					#stringToFilter: 
					#printSelector: 
					#filterToString: ) 
				#(#ComboBoxSpec 
					#layout: #(#Rectangle 232 196 372 220 ) 
					#name: #volumeNamesWidget 
					#model: #volumeName 
					#comboList: #volumeNames ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 7 228 104 252 ) 
					#name: #acceptButton 
					#model: #okPressed 
					#label: 'OK' 
					#isDefault: true 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 109 228 204 252 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) ) ) )</body>

<body package="xDoc" selector="windowSpec2">windowSpec2
	"UIPainter new openOnClass: self andSelector: #windowSpec2"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: '' 
			#min: #(#{Core.Point} 612 493 ) 
			#max: #(#{Core.Point} 612 493 ) 
			#bounds: #(#{Graphics.Rectangle} 412 275 1024 768 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 82 376 ) 
					#name: #filenameLabel 
					#label: 'Filename:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 359 23 ) 
					#name: #fileTypeLabel 
					#label: 'File Type:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 67 ) 
					#name: #DirectoryLabel 
					#label: 'Directory:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 23 ) 
					#name: #volumeLabel 
					#label: 'Drive:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 359 67 ) 
					#name: #fileLabel 
					#label: 'File:' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 78 72 ) 
					#name: #directoryLabel ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 136 368 508 397 ) 
					#name: #fileName 
					#model: #fileName 
					#tabable: true ) 
				#(#{UI.SequenceViewSpec} 
					#layout: #(#{Graphics.Rectangle} 266 94 595 348 ) 
					#name: #fileNamesList 
					#flags: 15 
					#model: #fileNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#{UI.SequenceViewSpec} 
					#layout: #(#{Graphics.Rectangle} 16 94 244 348 ) 
					#name: #directoryNamesWidget 
					#flags: 15 
					#model: #directoryNames 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#{UI.ComboBoxSpec} 
					#layout: #(#{Graphics.Rectangle} 415 15 595 44 ) 
					#model: #filter 
					#type: #object 
					#comboList: #filters 
					#readSelector: 
					#stringToFilter: 
					#printSelector: 
					#filterToString: ) 
				#(#{UI.ComboBoxSpec} 
					#layout: #(#{Graphics.Rectangle} 64 15 244 44 ) 
					#name: #volumeNamesWidget 
					#model: #volumeName 
					#comboList: #volumeNames ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 220 413 317 437 ) 
					#name: #acceptButton 
					#model: #okPressed 
					#label: 'OK' 
					#isDefault: true 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 343 413 438 437 ) 
					#name: #cancelButton 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 82 433 ) 
					#name: #Label1 
					#label: 'Label' ) ) ) )</body>
</methods>


<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>file utils</category>

<body package="xDoc" selector="addAndSelectFilter:description:">addAndSelectFilter: filterArg description: descArg 
	self addFilter: filterArg description: descArg.
	self filter: self filters value last</body>

<body package="xDoc" selector="addCommonFilter">addCommonFilter
	self addFilter: '*.pcl' description: 'Parcels'.
	self addFilter: '*.st' description: 'ST Source'.
	self addFilter: '*.txt' description: 'Text Files'.
	self addFilter: '*.*' description: 'All Files'.
	self filter: '*.*'</body>

<body package="xDoc" selector="addFilter:description:">addFilter: aFilter description: aDescription
	"Add an entry into the filters dictionary which becomes the filter list for the dialog box.  The 	description is the text to be displayed.  aFilter is the filter string used for matching 
	eg. var addFilter: '*.txt' description: 'Text Files' "

	self filters value add: (aFilter-&gt;aDescription).</body>

<body package="xDoc" selector="addFilters:">addFilters: anArray
	"add a set of filters"

	anArray do: [:each |
		self addFilter: each filter description: each description].

	self filter: (anArray at: 1) filter</body>

<body package="xDoc" selector="filterToString:">filterToString: anAssociation
	"Private - convert from a filter to its description"

	anAssociation = '' 
		ifTrue:[^nil]
		ifFalse:[^anAssociation value]</body>

<body package="xDoc" selector="processEnteredPath">processEnteredPath
	"Private - Handles input for user specified path."

	| leftovers pathComponents |
	self fileName value isEmpty not
		ifTrue: 
			[leftovers := self updatePath: self fileName value.
			pathComponents := Filename components: self fileName value.
			self fileName retractInterestsFor: self.
			leftovers = 1
				ifTrue: 
					["Filename was given as last element of path"
					self fileName value: pathComponents last.
					(self stringHasWildcard: pathComponents last) not ifTrue: [self okPressed]].
			leftovers = 0 ifTrue: ["Entered a directory"
				self fileName value: String new].
			self fileName onChangeSend: #enteredPath to: self]</body>

<body package="xDoc" selector="setVolumeAsEmpty">setVolumeAsEmpty
	"Private - Found a volume that is not valid, eg floppy drive with no floppy.  Set the list of 
	directories and files as empty"

	super setVolumeAsEmpty.
	fileNames list: List new.</body>

<body package="xDoc" selector="stringToFilter:">stringToFilter: aString
	"Private - Convert from a filter description to the filter"

	filters value do: [ :anElement | aString = anElement value 
		ifTrue: [ ^anElement ] ]</body>

<body package="xDoc" selector="updatePath1:">updatePath1: aPathString 
	"Private - Handles input for user specified path."

	| leftovers pathComponents |
	pathComponents := Filename components: aPathString.
	leftovers := self parsePath: aPathString accountForFilename: true.
	leftovers &gt; 1
		ifTrue: [Dialog warn: '"' , (self buildPath: aPathString) , '" is not a valid path.']
		ifFalse: 
			[self setDirectoryLabel.
			(leftovers = 1 and: [self stringHasWildcard: pathComponents last])
				ifTrue: [self updateCurrentDirectoryContents: pathComponents last]
				ifFalse: [self updateCurrentDirectoryContents: nil]].
	^leftovers</body>

<body package="xDoc" selector="updatePath:">updatePath: aPathString 
	"Private - Handles input for user specified path."

	| leftovers pathComponents |
	pathComponents := Filename components: aPathString.
	leftovers := self parsePath: aPathString accountForFilename: true.
	leftovers &gt; 1
		ifTrue: [Dialog warn: '"' , (self buildPath: aPathString) , '" is not a valid path.']
		ifFalse: 
			[self setDirectoryLabel.
			(leftovers = 1 and: [self stringHasWildcard: pathComponents last])
				ifTrue: [self addAndSelectFilter: pathComponents last description: pathComponents last].
			self updateCurrentDirectoryContents: nil].
	^leftovers</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>events</category>

<body package="xDoc" selector="changedDirectory">changedDirectory
	"Private - A click in the Directory list widget has occurred and we must update."

	super changedDirectory.
	self fileNames selection: self fileName value</body>

<body package="xDoc" selector="changedFile">changedFile
	"Private - Update the file name input field with the file selected in the file List box."

	(self fileNames selection = 0 | self fileNames selection isNil)
		ifFalse: [ self fileName retractInterestsFor: self.
			self fileName: self fileNames selection.
			self fileName onChangeSend: #enteredPath to: self ]</body>

<body package="xDoc" selector="enteredPath">enteredPath
	"Private - Handles input for user specified path."
	
	self builder keyboardProcessor focusIsShifting ifFalse: [ ^self ].
	self processEnteredPath</body>

<body package="xDoc" selector="updateCurrentDirectoryContents:">updateCurrentDirectoryContents: filterString 
	"Private - open the current directory and update directoryNames 
	and fileNames instance variables 
	with the contents of the directory"

	| temp list fullList dList fList originalCursor filterPattern entryFullPath |
	filterString isNil
		ifTrue: [self filters value isEmpty
				ifTrue: [filterPattern := '']
				ifFalse: [filterPattern := self filter value key]]
		ifFalse: [filterPattern := filterString].
	originalCursor := Cursor currentCursor.
	Cursor wait showWhile: [(self pathExists: self volumeName value)
			ifTrue: 
				[Object errorSignal
					handle: 
						[:ex | 
						directoryNames list: List new.
						fileNames list: List new.
						originalCursor show.
						^nil]
					do: 
						[temp := (self buildPath: String new) asFilename.
						list := temp directoryContents asSortedCollection.
						fullList := (temp filesMatching: '*') asSortedCollection].
				dList := List new.
				fList := List new.
				list with: fullList
					do: 
						[:directoryEntry :directoryEntryPath | 
						entryFullPath := Filename concreteClass new named: directoryEntryPath.
						entryFullPath isReadable ifTrue: [entryFullPath isDirectory
								ifTrue: [dList add: directoryEntry]
								ifFalse: [filterPattern isEmpty
										ifTrue: [fList add: directoryEntry]
										ifFalse: [(filterPattern match: directoryEntry)
												ifTrue: [fList add: directoryEntry]]]]].
				(self directoryName asString match: self directoryName asFilename head)
					ifFalse: [dList addFirst: '..'].	"if not at top of dir hierarchy"
				directoryNames list: dList.
				fileNames list: fList]]</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>accessing</category>

<body package="xDoc" selector="fileMustExist">fileMustExist
	"Specifies whether the file name specified must exist within the system in order to accept"

	^fileMustExist</body>

<body package="xDoc" selector="fileMustExist:">fileMustExist: aBoolean
	"Specifies whether the file name specified must exist within the system in order to accept"

	fileMustExist := aBoolean</body>

<body package="xDoc" selector="fileName">fileName
	"Returns the filename.ext string"

	fileName isNil ifTrue: [ fileName := String new asValue ].
	^fileName</body>

<body package="xDoc" selector="fileName:">fileName: aName 
	"Assign the filename.ext"

	aName ~= self fileName value ifTrue: [self fileName value: (aName isNil
				ifTrue: [String new]
				ifFalse: [aName])]</body>

<body package="xDoc" selector="fileNames">fileNames
	"Private - List of filenames within the current subdirectories"

	^fileNames</body>

<body package="xDoc" selector="fileNames:">fileNames: aNameCollection
	"Private - assign the list of filenames within the current subdirectories"

	fileNames := aNameCollection</body>

<body package="xDoc" selector="filter">filter
	"Returns the current filter in effect"

	^filter</body>

<body package="xDoc" selector="filter:">filter: aFilter
	"Assign the default filter value for File Dialog. The filter must exist within the list of filters or this 	operation is ignored.  If no filter is provided then all files are displayed."

	filter value:  aFilter.</body>

<body package="xDoc" selector="filters">filters
	"Collection of current active filters"

	^filters</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>private</category>

<body package="xDoc" selector="getTextInputField">getTextInputField

	^#fileName</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>initialize-release</category>

<body package="xDoc" selector="initialize">initialize
	"Private - Initialize dialog to have default values."

	super initialize.
	fileName := String new asValue.
	filter := '' asValue.
	filters := List new asValue.
	title := String new.
	fileNames := SelectionInList new.
	fileMustExist := false.
	promptForOverwrite := false.</body>

<body package="xDoc" selector="initializeNotification">initializeNotification
	"Private - update dependencies"

	super initializeNotification.
 	self filter onChangeSend: #updateCurrentDirectoryContents: to: self.
	self fileName onChangeSend: #enteredPath to: self.
	fileNames selectionIndexHolder onChangeSend: #changedFile to:self.

	(self builder componentAt: #fileNamesList) widget controller setDispatcher:
		(UIDispatcher new doubleClick: [self fileName value = '' ifFalse: [accept value: true]]).</body>

<body package="xDoc" selector="setDirectoryLabel">setDirectoryLabel
	"Private - Update the label which specifies the current path"
	|labelWidgetWrapper|

	(labelWidgetWrapper := self builder componentAt: #directoryLabel) isNil
		ifFalse: [ labelWidgetWrapper labelString: ( self buildPath: String new ) ]</body>
</methods>

<methods>
<class-id>UI.CommonFileSelectionDialog</class-id> <category>api</category>

<body package="xDoc" selector="okPressed">okPressed
	"Private - check if path is valid."

	((self pathExists: (self buildPath: self fileName value))
		and: [(self buildPath: self fileName value) asFilename isDirectory not])
		ifTrue: 
			[self promptForOverwrite
				ifTrue: ["valid file exists on the system"
					(Dialog confirm: (self buildPath: self fileName value)
							, ' exists. Overwrite?')
						ifTrue: [self accept value: true]]
				ifFalse: [self accept value: true].
			^self].
	self fileMustExist
		ifTrue: [Dialog warn: '"' , self fileName value , '" does not exist.']
		ifFalse: [(self filenameIsValid: self fileName value)
				ifTrue: [self accept value: true]
				ifFalse: [Dialog warn: '"' , self fileName value , '" is not a valid file path.']]</body>

<body package="xDoc" selector="open">open
	"Open the dialog box for opening files. "

	self title isEmpty ifTrue: [self title: 'Open'].
	^self openDialog: 'Open'</body>

<body package="xDoc" selector="openDialog:">openDialog: acceptButtonString
	"Private - Create and display a File Dialog box."
	| spec saveFileName |

	self filters value isEmpty
		ifTrue: [ self filter: String new ]
		ifFalse: [ self filter value isEmpty
			ifTrue:[ self filter: ( self filters value at: 1 ) ]
			ifFalse:[ self filter: ( self filters value 
				detect: [ :filterEntry | self filter value = filterEntry key ] 
				ifNone:[ self filters value at: 1 ] ) ] ].
	saveFileName := self fileName value. 
	self builder source: self.
	spec := self class interfaceSpecFor: #windowSpec.
	self allButOpenFrom:spec.
	openedDialog := true.
	self builder window label: self title.
	self initializeNotification.
	self initVolumeAndDirectory.

	( self builder componentAt: #acceptButton ) labelString: acceptButtonString.
	"self setLabels." "Don't know why this is here. It messes up the font size. ASKoh"
	Filename volumeSeparator isNil
		ifTrue: [ ( self builder componentAt: #volumeNamesWidget ) beInvisible.
				( self builder componentAt: #volumeLabel ) beInvisible ].
	self fileName: saveFileName.
	self fileNames selection: saveFileName.
	openedDialog := true.
	self builder openDialog.
	( self accept value )
		ifFalse: [ ^nil ]
		ifTrue: [ self fileName value = nil
			ifTrue: [ ^nil ]
			ifFalse: [ self saveDialogState.
				^self buildPath: self fileName value ] ]</body>

<body package="xDoc" selector="promptForOverwrite">promptForOverwrite
	"display message box prompting user to overwrite existing file"

	^promptForOverwrite</body>

<body package="xDoc" selector="promptForOverwrite:">promptForOverwrite: aBoolean
	"display message box prompting user to overwrite existing file"

	promptForOverwrite := aBoolean</body>

<body package="xDoc" selector="save">save
	"Open a dialog for 'Save As' file"

	self title isEmpty ifTrue: [ self title: 'Save As' ].
	^self openDialog: 'Save'</body>
</methods>


<methods>
<class-id>OS.MacFilename class</class-id> <category>StDoc</category>

<body package="xDoc" selector="volumeSeparator">volumeSeparator
	^'::'</body>
</methods>


<methods>
<class-id>UI.CommonFileFilter class</class-id> <category>As yet unclassified</category>

<body package="xDoc" selector="filter:description:">filter: aFilter description: aDescription
	^self new filter: aFilter; description: aDescription</body>
</methods>


<methods>
<class-id>UI.CommonFileFilter</class-id> <category>accessing</category>

<body package="xDoc" selector="description">description

	^description</body>

<body package="xDoc" selector="description:">description: aValue

	description := aValue</body>

<body package="xDoc" selector="filter">filter

	^filter</body>

<body package="xDoc" selector="filter:">filter: aValue

	filter := aValue</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdData class</class-id> <category>class initialization</category>

<body package="xDoc" selector="initialize">initialize
	"self initialize."

	| sponsorDir |
	AdxxxBy32s := OrderedCollection new.
	AdxxxBy60s := OrderedCollection new.
	Titles := OrderedCollection new.
	sponsorDir := Filename fromComponents: #('.' 'resource' 'sponsor').
	sponsorDir directoryContents
		do: 
			[:dir | 
			| companyDir adDir fileName |
			companyDir := sponsorDir construct: dir.
			adDir := companyDir construct: 'adxxxby32'.
			fileName := adDir construct: 'link.txt'.
			fileName definitelyExists
				ifTrue: 
					[| fileStream stringStream bmp http bmpFile adImage previousImage |
					previousImage := nil.
					fileStream := fileName readStream.
					
					[stringStream := fileStream contents cleanSourceFromSelf readStream.
					[stringStream atEnd]
						whileFalse: 
							[stringStream skipSeparators.
							bmp := stringStream upToSeparator.
							stringStream skipSeparators.
							http := stringStream upToSeparator.
							bmp isEmpty not
								ifTrue: 
									[adImage := AdImage new.
									adImage company: dir.
									adImage image: (bmp = 'ditto'
											ifTrue: [previousImage image]
											ifFalse: 
												[bmpFile := adDir construct: bmp.
												bmpFile definitelyExists
													ifTrue: [CachedImage on: (ImageReader fromFile: bmpFile) image]
													ifFalse: [self halt: 'Ad bmp is not found. Check link.txt']]).
									adImage http: (http = 'ditto'
											ifTrue: [previousImage http]
											ifFalse: [http]).
									AdxxxBy32s add: adImage.
									previousImage := adImage]]]
						ensure: [fileStream close]].
			fileName := companyDir construct: 'title.txt'.
			fileName definitelyExists
				ifTrue: 
					[| fileStream stringStream title adTitle previousTitle |
					previousTitle := nil.
					fileStream := fileName readStream.
					
					[stringStream := fileStream contents cleanSourceFromSelf readStream.
					[stringStream atEnd]
						whileFalse: 
							[stringStream skipSeparators.
							title := stringStream upTo: Character cr.
							adTitle := AdTitle new.
							adTitle company: dir.
							adTitle title: (title = 'ditto'
									ifTrue: [previousTitle title]
									ifFalse: [title]).
							Titles add: adTitle.
							previousTitle := adTitle]]
						ensure: [fileStream close]]]</body>

<body package="xDoc" selector="initialize1">initialize1
	"self initialize1."

	| sponsorDir |
	AdxxxBy32s := OrderedCollection new.
	AdxxxBy60s := OrderedCollection new.
	Titles := OrderedCollection new.
	sponsorDir := Filename fromComponents: #('.' 'resource' 'sponsor').
	sponsorDir directoryContents
		do: 
			[:dir | 
			| companyDir adDir fileName |
			companyDir := sponsorDir construct: dir.
			adDir := companyDir construct: 'adxxxby32'.
			fileName := adDir construct: 'link.txt'.
			fileName definitelyExists
				ifTrue: 
					[| fileStream stringStream bmp http bmpFile adImage previousImage |
					fileStream := fileName readStream.
					
					[stringStream := fileStream contents cleanSourceFromSelf readStream.
					[stringStream atEnd]
						whileFalse: 
							[stringStream skipSeparators.
							bmp := stringStream upToSeparator.
							stringStream skipSeparators.
							http := stringStream upToSeparator.
							bmpFile := adDir construct: bmp.
							bmpFile definitelyExists
								ifTrue: 
									[adImage := AdImage new.
									adImage company: dir.
									adImage image: (bmp = 'ditto'
											ifTrue: [previousImage image]
											ifFalse: [CachedImage on: (ImageReader fromFile: bmpFile) image]).
									adImage http: (http = 'ditto'
											ifTrue: [previousImage http]
											ifFalse: [http]).
									AdxxxBy32s add: adImage.
									previousImage := adImage]]]
						ensure: [fileStream close]].
			fileName := companyDir construct: 'title.txt'.
			fileName definitelyExists
				ifTrue: 
					[| fileStream stringStream title adTitle previousTitle |
					fileStream := fileName readStream.
					
					[stringStream := fileStream contents cleanSourceFromSelf readStream.
					[stringStream atEnd]
						whileFalse: 
							[stringStream skipSeparators.
							title := stringStream upTo: Character cr.
							adTitle := AdTitle new.
							adTitle company: dir.
							adTitle title: (title = 'ditto'
									ifTrue: [previousTitle title]
									ifFalse: [title]).
							Titles add: adTitle.
							previousTitle := adTitle]]
						ensure: [fileStream close]]]</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdData class</class-id> <category>accessing</category>

<body package="xDoc" selector="adTitle">adTitle
	"Return an advertisement randomly."

	| index |
	index := Time millisecondClockValue \\ Titles size + 1.
	^Titles at: index</body>

<body package="xDoc" selector="adTitleFor:">adTitleFor: companyString 
	"Return an advertisement randomly for the particular company."

	| index coTitles |
	coTitles := Titles select: [:title | title company = companyString].
	coTitles isEmpty ifTrue: [self error: ('Sponsor name &lt;1s&gt; is not found.' expandMacrosWith: companyString printString)].
	index := Time millisecondClockValue \\ coTitles size + 1.
	^coTitles at: index</body>

<body package="xDoc" selector="adxxxBy32">adxxxBy32
	"Return an advertisement randomly."

	| index |
	index := Time millisecondClockValue \\ AdxxxBy32s size + 1.
	^AdxxxBy32s at: index</body>

<body package="xDoc" selector="adxxxBy32For:">adxxxBy32For: companyString 
	"Return an advertisement randomly for the particular company."

	| index coAdxxxBy32s |
	coAdxxxBy32s := AdxxxBy32s select: [:adxxxBy32 | adxxxBy32 company = companyString].
	coAdxxxBy32s isEmpty ifTrue: [self error: ('Sponsor name &lt;1s&gt; is not found.' expandMacrosWith: companyString printString)].
	index := Time millisecondClockValue \\ coAdxxxBy32s size + 1.
	^coAdxxxBy32s at: index</body>

<body package="xDoc" selector="adxxxBy60">adxxxBy60
	"Return an advertisement randomly."

	| index |
	index := Time millisecondClockValue \\ AdxxxBy60s size + 1.
	^AdxxxBy60s at: index</body>

<body package="xDoc" selector="adxxxBy60For:">adxxxBy60For: companyString 
	"Return an advertisement randomly for the particular company."

	| index coAdxxxBy60s |
	coAdxxxBy60s := AdxxxBy60s select: [:adxxxBy60 | adxxxBy60 company = companyString].
	coAdxxxBy60s isEmpty ifTrue: [self error: ('Sponsor name &lt;1s&gt; is not found.' expandMacrosWith: companyString printString)].
	index := Time millisecondClockValue \\ coAdxxxBy60s size + 1.
	^coAdxxxBy60s at: index</body>
</methods>

<methods>
<class-id>StCAD.StDoc.AdData class</class-id> <category>sponsor</category>

<body package="xDoc" selector="openAshlarVellumText">openAshlarVellumText
	| labelString text stop block start app |
	labelString := 'Ashlar-Vellum          ' , (StCAD.StDoc.AdData adTitleFor: 'ashlar-vellum') title.
	text := #'
Ashlar-Vellum''s Argon
for MAC and Windows

The new 3D modeling tool that is exceptionally powerful, exceptionally easy and exceptionally affordable! Based on the award winning technology of Ashlar-Vellum Solids, Argon offers incredibly powerful and easy to use free-form Wireframe, Surfacing, and Solid modeling. Argon gives you everything you need to easily create virtually any shape you can dream up thanks to a smooth interface that allows you to concentrate on the task at hand, not the software... all at a breakthrough, affordable price! Now with Argon, anyone can do Advanced 3D Modeling...Just Create It!

Try Ashlar-Vellum''s Argon for free at 
http://www.ashlar-vellum.com
or click the Advertisement at the bottom of this window.
'.
	text := text asText.
	stop := 1.
	block := 
			[:string :emphasis | 
			start := text findString: string startingAt: stop.
			stop := start + string size - 1.
			text
				emphasizeFrom: start
				to: stop
				with: emphasis].
	block value: 'Ashlar-Vellum''s Argon' value: #(#bold #large).
	block value: 'for MAC and Windows' value: #(#bold).
	block value: 'Ashlar-Vellum Solids' value: #(#bold).
	block value: 'free-form Wireframe, Surfacing, and Solid modeling' value: #(#bold).
	block value: 'Advanced 3D Modeling' value: #(#bold).
	block value: 'Ashlar-Vellum''s Argon' value: #(#bold).
	block value: 'http://www.ashlar-vellum.com' value: #(#bold).
	app := StCAD.StDoc.Editor new.
	app textHolder: text asText asValue.
	app adButton adImage: (StCAD.StDoc.AdData adxxxBy32For: 'ashlar-vellum').
	app openInterface: #readOnlyWindowSpec.
	app builder window label: labelString asString.
	^app builder</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdData</class-id> <category>accessing</category>

<body package="xDoc" selector="company">company
	^company</body>

<body package="xDoc" selector="company:">company: string 
	company := string asString</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdImage</class-id> <category>accessing</category>

<body package="xDoc" selector="http">http
	^http</body>

<body package="xDoc" selector="http:">http: string 
	http := string asString</body>

<body package="xDoc" selector="image">image
	^image</body>

<body package="xDoc" selector="image:">image: cachedImage 
	image := cachedImage</body>
</methods>


<methods>
<class-id>StCAD.StDoc.AdTitle</class-id> <category>accessing</category>

<body package="xDoc" selector="title">title
	^title</body>

<body package="xDoc" selector="title:">title: string 
	title := string asString</body>
</methods>


<methods>
<class-id>UI.MenuBar</class-id> <category>StDoc</category>

<body package="xDoc" selector="updateMenu">updateMenu
	"Place the menu buttons after removing the old ones."

	| menu oldPreferredBounds oldBounds |
	oldPreferredBounds := self preferredBounds.
	oldBounds := self bounds.
	components do: [:c | c release].
	components := OrderedCollection new.
	menuButtons := OrderedCollection new.
	preferredBounds := nil.
	menu := menuChannel value.
	menu == nil ifTrue: [^self].
	menu menuItems
		do: 
			[:menuItem | 
			| menuButton wrapper |
			menuButton := self
						newButtonLabeled: menuItem label
						accessCharacter: menuItem accessCharacterPosition
						menu: menuItem submenuHolder.
			menuButton model: menuItem.
			performer removeDependent: menuButton.
			menuButtons addLast: menuButton.
			wrapper := BoundedWrapper on: menuButton.
			wrapper layout: nil.
			components addLast: wrapper.
			wrapper container: self].	"Allow dependent resizing to happen. See Class 
	ReComposingComposite. 
	The interaction will also cause bounds: to be sent to the receiver. 
	See Class MenuWrapper."
	self changedPreferredBounds: oldPreferredBounds.
	self invalidateRectangle: (oldBounds merge: self bounds)</body>
</methods>


<initialize>
<variable-id>StCAD.StDoc.AdData.AdxxxBy32s</variable-id>
</initialize>

<initialize>
<variable-id>StCAD.StDoc.AdData.AdxxxBy60s</variable-id>
</initialize>

<initialize>
<variable-id>StCAD.StDoc.AdData.Titles</variable-id>
</initialize>

<initialize>
<class-id>UI.CommonDirectorySelectionDialog</class-id>
</initialize>

<initialize>
<class-id>UI.CommonMessageDialog</class-id>
</initialize>

<initialize>
<class-id>StCAD.StDoc.AdData</class-id>
</initialize>


</st-source>
