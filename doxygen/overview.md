# Overview

**libdwp** is the Digital Workprint Library of [Magic Lantern](https://github.com/magic-lantern-studio). A Digital Workprint (a `.dwp` file) describes a title: its scenes, groups and actors, the roles, sets and stages that present them, and the media that they use. The library reads, holds, checks, changes and writes workprints. These pages describe the public headers of [mle-core-dwp](https://github.com/magic-lantern-studio/mle-core-dwp), which are installed in `$MLE_ROOT/include/mle`.

Include a header as `#include "mle/DwpItem.h"` (with `$MLE_ROOT/include` on the include path), and link with `libdwp`, or with `libdwpd` for a Debug build. The library is built on the [utility](https://magic-lantern-studio.github.io/mle-core-util/) and [math](https://magic-lantern-studio.github.io/mle-core-math/) libraries.

A workprint is a tree of items. MleDwpItem is the base class of all of them.

## Using a workprint

| Header | Provides |
|--------|----------|
| Dwp.h | mleDwpInit(), which initializes the library |
| DwpLoad.h | mlLoadWorkprint(), mlGetWorkprint() and mlSetWorkprint() |
| DwpInput.h, DwpOutput.h | MleDwpInput and MleDwpOutput, the source and destination of a workprint |
| DwpInclude.h | MleDwpInclude, the inclusion of one file in another |
| DwpItem.h | MleDwpItem, the base class of the workprint items |
| DwpFinder.h | MleDwpFinder, which finds items by name, type or other criteria |
| DwpDiscriminator.h, DwpTagDiscriminator.h, DwpTagAllDiscriminator.h | objects that control which items a traversal visits, such as by tag |
| DwpChecker.h | MleDwpChecker, which checks a workprint for problems |
| DwpMonitor.h, DwpNotifier.h | notification when items change or are deleted |

## Title structure

| Header | Provides |
|--------|----------|
| DwpScene.h | MleDwpScene, the largest unit of actors that is loaded at run time |
| DwpGroup.h, DwpGroupRef.h | MleDwpGroup, the smallest unit of actors that is loaded, and a reference to a group |
| DwpCast.h, DwpCastRef.h | MleDwpCast and MleDwpCastRef |
| DwpBoot.h | MleDwpBoot, a group that is loaded when the title begins |
| DwpActor.h, DwpActorDef.h, DwpActorTemplate.h, DwpActorSet.h | actors, their classes and templates, and the actors of a group that share a set |
| DwpPropertyDef.h, DwpProperty.h, DwpLimits.h | the properties of a class, their values and limits |
| DwpPackage.h | MleDwpPackage, the package that an actor class belongs to |

## Presentation and media

| Header | Provides |
|--------|----------|
| DwpRoleDef.h, DwpRoleBinding.h, DwpRoleAttachment.h, DwpRoleSetMapping.h | role classes, and how the roles of actors are made, attached and placed in sets |
| DwpSetDef.h, DwpSet.h | set classes and sets |
| DwpStageDef.h, DwpStage.h | stage classes and stages |
| DwpMedia.h, DwpMediaRef.h, DwpMediaRefClass.h, DwpMediaRefSource.h, DwpMediaRefTarget.h, DwpConverter.h | media, the references to it, and how it is converted |
| DwpHeaderFile.h, DwpSourceFile.h, DwpDSOFile.h, DwpFile.h, DwpFiletype.h | the files of a title |

## Data types

| Header | Provides |
|--------|----------|
| DwpDatatype.h, DwpDataUnion.h | MleDwpDatatype, the base of the data types, and a container for their values |
| DwpInt.h, DwpFloat.h, DwpScalar.h, DwpString.h, DwpEnum.h, DwpEnumDef.h | numbers, strings and enumerations |
| DwpVector2.h, DwpVector3.h, DwpVector4.h, DwpRotation.h, DwpTransform.h, DwpMatrix34.h | vectors, rotations and transforms |
| DwpFloat3.h, DwpFloat4.h, DwpIntArray.h, DwpFloatArray.h, DwpScalarArray.h, DwpVector3Array.h | tuples and arrays |
| DwpVoidStarType.h | MleDwpVoidStar and MleDwpMediaRefType |

## Support

| Header | Provides |
|--------|----------|
| DwpDict.h, DwpStrKeyDict.h, DwpArray.h | the dictionaries and arrays of the library |
| DwpContainer.h, DwpUnknown.h | a plain container item, and an item of a type that is not known |
| DwpFilename.h | MleDwpFilename, a file name utility |
| DwpTblMgr.h | tables of the classes and items of a title |
| DwpCommonDefs.h, DwpCommonTypes.h, DwpPlatformDefs.h, DwpPlatformTypes.h | common and platform definitions and types |

The delegate and forum headers (DwpDelegateDef.h, DwpDelegateBinding.h, DwpDelegateAttachment.h, DwpDelegateForumMapping.h, DwpForumDef.h and DwpForum.h) are deprecated.

## Unix manual pages

The same reference is available as section 3 manual pages: [download dwp-man-pages.tar.gz](dwp-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p dwp-man && tar -xzf dwp-man-pages.tar.gz -C dwp-man
man -M "$PWD/dwp-man" MleDwpItem
~~~~

## About these pages

The reference is generated from the headers as they are, including what only a Debug build (`MLE_DEBUG`) declares. Some declarations have no description yet.
