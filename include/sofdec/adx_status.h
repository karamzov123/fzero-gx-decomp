#ifndef SOFDEC_ADX_STATUS_H
#define SOFDEC_ADX_STATUS_H

/* ADXTHandle.status, ADXT_GetStat() */
enum {
    ADXT_STATUS_STOP = 0,
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4, /* all is decoded, the rest is played */
    ADXT_STATUS_PLAY_END = 5,
    ADXT_STATUS_ERROR = 6,
};

/* AdxSjdHandle.status, ADXSJD_GetStat() */
enum {
    ADXSJD_STATUS_STOP = 0,
    ADXSJD_STATUS_HEADER = 1, /* waits for the header */
    ADXSJD_STATUS_DECODING = 2,
    ADXSJD_STATUS_INPUT_END = 3,
    ADXSJD_STATUS_ERROR = 4,
};

/* AdxBasicDecoder.status, ADXB_GetStat() */
enum {
    ADXB_STATUS_STOP = 0,
    ADXB_STATUS_START = 1, /* a block waits for its expander */
    ADXB_STATUS_DECODING = 2,
    ADXB_STATUS_DONE = 3, /* the block is decoded; ADXB_Reset ends it */
};

/* AdxBasicDecoder.format_type, ADXB_GetFormat(). The library also tests 11, 15 and 20, which no decoder here sets. */
enum {
    ADX_FORMAT_ADX = 0,
    ADX_FORMAT_WAV = 1,
    ADX_FORMAT_SPSD = 2,
    ADX_FORMAT_AIFF = 3,
    ADX_FORMAT_AU = 4,
    ADX_FORMAT_AHX = 10,
};

/* AdxXpnd.status, ADXPD_GetStat() */
enum {
    ADXPD_STATUS_STOP = 0,
    ADXPD_STATUS_START = 1,
    ADXPD_STATUS_DECODING = 2,
    ADXPD_STATUS_DONE = 3,
};

/* ADXStream.status, ADXSTM_GetStat() */
enum {
    ADXSTM_STATUS_STOP = 1,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
};

/* LSCObject.state, LSC_GetStat() */
enum {
    LSC_STATUS_STOP = 0,
    LSC_STATUS_WAIT = 1, /* started, but no file is entered */
    LSC_STATUS_READING = 2,
    LSC_STATUS_ERROR = 3,
};

/* LSCStreamInfo.state */
enum {
    LSC_STREAM_WAIT = 0,
    LSC_STREAM_READING = 1,
    LSC_STREAM_END = 2,
};

#endif
