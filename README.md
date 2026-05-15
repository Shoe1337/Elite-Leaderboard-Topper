Massive credits to MyCrowSoft, for building and originally selling this to Nexus who then released it. 
Check out [xbGuard](https://xbguard.live/)
![alt text](https://i.vgy.me/PtBLCF.png "xbGuard")


# Elite-Leaderboard-Topper
Tool used to max out leaderboard stats on most games not all 


Shoe's documentation on how this works :

In the source you will see various things, some of which you may know more than what i do. 

Lets start with the leaderboard values and how i managed to grab certain ones so it didnt just max everything and anything. 

in the source you will see a XSessionWriteStats one has been commented out which is the one we will take a quick look at. 
``` cpp
switch (prop->value.type) {
case XUSER_DATA_TYPE_INT32:
				sprintf(buf, "View:%lu Index:%lu ID:0x%08X INT32:%d\r\n",
					viewIndex, propIndex, prop->dwPropertyId, prop->value.nData);
				break;

case XUSER_DATA_TYPE_INT64:
				sprintf(buf, "View:%lu Index:%lu ID:0x%08X INT64:%lld\r\n",
					viewIndex, propIndex, prop->dwPropertyId, prop->value.i64Data);
				break;

case XUSER_DATA_TYPE_FLOAT:
				sprintf(buf, "View:%lu Index:%lu ID:0x%08X FLOAT:%f\r\n",
					viewIndex, propIndex, prop->dwPropertyId, prop->value.fData);
				break;

case XUSER_DATA_TYPE_DOUBLE:
				sprintf(buf, "View:%lu Index:%lu ID:0x%08X DOUBLE:%f\r\n",
					viewIndex, propIndex, prop->dwPropertyId, prop->value.dblData);
				break;

default:
				sprintf(buf, "View:%lu Index:%lu ID:0x%08X Type:%u\r\n",
					viewIndex, propIndex, prop->dwPropertyId, prop->value.type);
				break;
```
This is basically requesting the game to print all the pveiws tables that are currently active, this will print it to xbWatson or any other debugging program you decide to you (may have to alter it slightly) 
```
View 0 = Accuracy leaderboard
Index 0 | ID 0x10000026 | INT32 | Prestige / rank group
Index 1 | ID 0x20000021 | INT64 | XP / profile progression
Index 2 | ID 0x20000024 | INT64 | Accuracy
Index 3 | ID 0x10000022 | INT32 | Hits
Index 4 | ID 0x10000023 | INT32 | Misses
View 1 = Score leaderboard
Index 0 | ID 0x10000026 | INT32 | Prestige / rank group
Index 1 | ID 0x20000021 | INT64 | XP / profile progression
Index 2 | ID 0x20000001 | INT64 | Score
Index 3 | ID 0x10000020 | INT32 | Time played
View 2 = Wins leaderboard
Index 0 | ID 0x10000026 | INT32 | Prestige / rank group
Index 1 | ID 0x20000021 | INT64 | XP / profile progression
Index 2 | ID 0x2000001C | INT64 | Wins
Index 3 | ID 0x1000001D | INT32 | Losses
Index 4 | ID 0x1000001E | INT32 | Unknown / supporting wins stat
Index 5 | ID 0x1000001F | INT32 | Win streak
View 3 = Kills leaderboard
Index 0 | ID 0x10000026 | INT32 | Prestige / rank group
Index 1 | ID 0x20000021 | INT64 | XP / profile progression
Index 2 | ID 0x20000001 | INT64 | Kills
Index 3 | ID 0x10000003 | INT32 | Deaths
Index 4 | ID 0x10000018 | INT32 | Unknown / supporting kills stat
Index 5 | ID 0x1000001B | INT32 | Unknown / supporting kills stat
```
this is the result you should get but will list your leaderboard current stats instead. this is just a trimmed down and labelled version from what i could gather. 

Now that we have them value i took them n made my own method to set them: see below. 
``` cpp
if (viewIndex == 1 &&
				propIndex == 3 &&
				prop->dwPropertyId == 0x10000020 &&
				prop->value.type == XUSER_DATA_TYPE_INT32)
{
				prop->value.nData = 0;
}                     //8639913600
//score
if (viewIndex == 1 &&
				prop->dwPropertyId == 0x20000001 &&
				prop->value.type == XUSER_DATA_TYPE_INT64)
{
				prop->value.i64Data = INT64_MAX;
}
//wins
if (viewIndex == 2 &&
				prop->dwPropertyId == 0x2000001C &&
				prop->value.type == XUSER_DATA_TYPE_INT64)
{
				prop->value.i64Data = INT64_MAX;
}
// kills
if (viewIndex == 3 &&
				prop->dwPropertyId == 0x20000001 &&
				prop->value.type == XUSER_DATA_TYPE_INT64)
{
				prop->value.i64Data = INT64_MAX;
}
//accuracy
if (viewIndex == 0 &&
				prop->dwPropertyId == 0x20000024 &&
				prop->value.type == XUSER_DATA_TYPE_INT64)
{
				prop->value.i64Data = INT64_MAX;
}
```
This is requesting to set the specific view tables to what value i want them to be, So instead of seeing 11th level one and just maxed out values i wanted to be a little different to everyone else. 
Note on the timeplayed its being read in seconds so you need to convert days to seconds. 

As you can see i maxed my score, wins, kills and accuracy out, which allowed me to keep my rank and any other stats i have prior. 

I look forward to other things you guys find feel free to contact me via discord 

Discord: ryannn6j
