#include<bits/stdc++.h>
using namespace std;

// Abstract Observer interface:subscribers must implement update()
class ISubscriber{
public:
    virtual void update() =0;
    virtual ~ISubscriber(){}  // virtual destructor for interface
};

// Abstract Observable interface: a youtube channel interface
class IChannel{
public:
    virtual void subscribe(ISubscriber* subscriber) =0;
    virtual void unsubscribe(ISubscriber* subscriber) =0;
    virtual void notifySubscribers() =0;
    virtual ~IChannel(){}  // virtual destructor for interface
};

// Concrete Subject: a youtube channerl that observers can subscribe to channel 
class Channel: public IChannel{
    private:
    vector<ISubscriber*> subscribers;
    string name;
    string latestVideo;
public:
    Channel(const string& name){
        this->name = name;
    }
    // Add a subscriber
    void subscribe(ISubscriber* subscriber) override{
        if(find(subscribers.begin(),subscribers.end(), subscriber) == subscribers.end()){
            subscribers.push_back(subscriber);
        }
    }
    // Remove a subscriber
    void unsubscribe(ISubscriber* subscriber)override{
        auto it = find(subscribers.begin(),subscribers.end(),subscriber);
        if(it != subscribers.end()){
            subscribers.erase(it);
        }
    }
    // Notify all subscribers about new video
    void notifySubscribers() override{
        for(auto subscriber: subscribers){
            subscriber->update();
        }
    }

    // upload a new video and notify subscribers
    void uploadVideo(const string& videoTitle){
        latestVideo = videoTitle;
        cout<<"Channel "<<name<<" uploaded a new video: "<<videoTitle<<endl;
        notifySubscribers();
    }
    // Read Video data
    string getVideoData() const{
        return "\nCheckout our Latest Video: "+latestVideo+" on channel "+name;
    }
};
// Concrete Observer: a subscriber that receives updates from channel
class Subscriber: public ISubscriber{
private:
     string name;
     Channel* channel;
public:
    Subscriber(const string& name, Channel* channel){
        this->name = name;
        this->channel = channel;
        // channel->subscribe(this);
    }
    // Called by channel; prints notification message
    void update() override{
        cout<<"Subscriber "<<name<<" received notification from channel: "<<channel->getVideoData()<<endl;
    }
};
int main(){
    // Create a channel
    Channel* techChannel = new Channel("TechWorld");

    // Create subscribers
    Subscriber* s1 = new Subscriber("Alice", techChannel);
    Subscriber* s2 = new Subscriber("Bob", techChannel);
    Subscriber* s3 = new Subscriber("Charlie", techChannel);

    // Subscribe to the channel
    techChannel->subscribe(s1);
    techChannel->subscribe(s2);
    techChannel->subscribe(s3);

    // Upload a new video
    techChannel->uploadVideo("Understanding Design Patterns in C++");
    
    // Unsubscribe Bob and upload another video
    techChannel->unsubscribe(s2);

    // upload another video
    techChannel->uploadVideo("Observer Design Pattern Explained");

    return 0;

}