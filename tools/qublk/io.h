// SPDX-FileCopyrightText: Samsung Electronics Co., Ltd
//
// SPDX-License-Identifier: BSD-3-Clause

#ifndef QUBLK_IO_H
#define QUBLK_IO_H

#include "qublk.h"

// Move 'bytes' of a request's data between the kernel and io->buf (user copy)
int
qublk_io_user_copy_in(struct qublk_queue *q, struct qublk_io *io, size_t bytes);
int
qublk_io_user_copy_out(struct qublk_queue *q, struct qublk_io *io, size_t bytes);

// Print why a request fails, once per request and rate limited per queue; returns 'result'
int
qublk_io_log_fail(struct qublk_queue *q, struct qublk_io *io, int result, const char *fmt, ...)
	__attribute__((format(printf, 4, 5)));

// The queues and their buffers; nothing of the ublk device is needed yet
int
qublk_io_init(struct qublk_dev *dev);
// Open /dev/ublkc<N> and map each queue's I/O descriptors
int
qublk_io_open(struct qublk_dev *dev);
void
qublk_io_fini(struct qublk_dev *dev);

// The I/O threads and their rings, waiting for qublk_io_threads_fetch()
int
qublk_io_threads_create(struct qublk_dev *devs, uint32_t ndevs, const uint16_t *cpus,
			uint16_t ncpus, struct qublk_thread **threads, uint32_t *nthreads);
// Once every device is opened: register its ublkc descriptor and send the FETCHes
int
qublk_io_threads_fetch(struct qublk_thread *threads, uint32_t nthreads);
void
qublk_io_threads_join(struct qublk_thread *threads, uint32_t nthreads);

#endif
