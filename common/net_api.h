#ifndef __NET_API__H__
#define __NET_API__H__
#include <sys/socket.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct net_sockfd_s net_sockfd_t;
struct net_sockfd_s {
    int sockfd;
    struct sockaddr_storage remote_addr;
};

#define net_sock_fd(s_ptr) ((s_ptr)->sockfd)
#define net_remote_addr(s_ptr) ((s_ptr)->remote_addr)

int net_socket(net_sockfd_t* sockobj, int domain, int type);
int net_bind(net_sockfd_t* sockobj, char *ip, unsigned short port);
int net_listen(net_sockfd_t* sockobj, int num);
int net_accept(net_sockfd_t* sockobj, net_sockfd_t* sock_conn);
int net_connect(net_sockfd_t* sockobj, char* remote_addr, unsigned short remote_port);
int net_connect_nonb(net_sockfd_t* sockobj, char* remote_addr, unsigned short remote_port, int timeout);
//add
int net_connect_domain(net_sockfd_t* sockobj, char* local_domain);
int net_recv_timedwait(net_sockfd_t * sockobj, const void *buf, size_t count, int milliseconds);

int net_udp_client(net_sockfd_t* sockobj);
int net_tcp_server(net_sockfd_t* sockobj, char *ip, unsigned short port, int blockflag);
int net_udp_server(net_sockfd_t* sockobj, char *ip, unsigned short port);
int net_tcp_connect(net_sockfd_t* sockobj, char *ip, int iPort, int timeout);
int net_tcp_connect_block(net_sockfd_t* sockobj, char *ip, int port);

int net_send(net_sockfd_t* sockobj, const void *buf, int len);
int net_sendn(net_sockfd_t* sockobj, const void *buf, int len);
int net_send_timeout(net_sockfd_t* sockobj, const char* inData, const int inLength, struct timeval* tvTimeOut);
int net_sendto(net_sockfd_t* sockobj, const void *buf, int len, char *ip, unsigned short port);
int net_sendto2(net_sockfd_t* sockobj, const void *buf, int buff_len,
                struct sockaddr * ptr_addr, int addr_len);
int net_sendto_peer(net_sockfd_t* sockobj, const void *buf, int buff_len);

int net_wait_writeable(int sockfd, int milliseconds);
int net_wait_readable(int sockfd, int milliseconds);
int net_writen_timedwait(int fd, void *buf, size_t count);
int net_read_timedwait(int fd, void *buf, size_t count, int milliseconds);

int net_recv(net_sockfd_t* sockobj, void *buf, int len);
int net_recvfrom(net_sockfd_t* sockobj, void *buf, int buff_len);

int net_close(net_sockfd_t* sockobj);

int net_mcast_join (net_sockfd_t* sockobj, char *ip);
int net_mcast_leave(net_sockfd_t* sockobj, char *ip);
int net_set_multicast_loop(net_sockfd_t* sockobj);
int net_bcast_join (net_sockfd_t* sockobj);

int net_set_socket_noblock(net_sockfd_t* sockobj);
int net_set_socket_block(net_sockfd_t* sockobj);
int net_set_reuse_addr(net_sockfd_t* sockobj, int flag);
int net_set_sendbuf_size(net_sockfd_t* sockobj, int isize);
int net_get_sendbuf_size(net_sockfd_t* sockobj);
int net_set_recvbuf_size(net_sockfd_t* sockobj, int isize);
int net_get_recvbuf_size(net_sockfd_t* sockobj);
int net_read_timeout(net_sockfd_t* sockobj, int timeout);
int net_write_timeout(net_sockfd_t* sockobj, int timeout);

int net_readn_timeout(net_sockfd_t* sockobj, void *buf, int len, unsigned int timeout);


#ifdef __cplusplus
}
#endif
#endif
