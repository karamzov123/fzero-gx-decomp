#ifndef GAME_LOAD_COMMAND_H
#define GAME_LOAD_COMMAND_H

/* LoadCommand.type; load_queue_file takes the first six kinds */
#define LOAD_CMD_NONE 0
#define LOAD_CMD_FILE 1
#define LOAD_CMD_FILE_LOCKED 2  /* kept when the other files are freed */
#define LOAD_CMD_ARCHIVE 3  /* each file in it gets a slot */
#define LOAD_CMD_ARCHIVE_LOCKED 4
#define LOAD_CMD_ARCHIVE_NAMED 5  /* the files are found by their own paths, the archive is not kept */
#define LOAD_CMD_ARCHIVE_NAMED_LOCKED 6
#define LOAD_CMD_READ_FIRST 7  /* 7 to 10: steps of a load */
#define LOAD_CMD_TRANSFER 8
#define LOAD_CMD_READ_NEXT 9
#define LOAD_CMD_FINISH 10
#define LOAD_CMD_SET_ARAM_CURSOR 11
#define LOAD_CMD_SET_BUFFER 12
#define LOAD_CMD_CALL 13
#define LOAD_CMD_CANCELED 14

#endif
