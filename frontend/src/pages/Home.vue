<template>
  <main class="home">
    <!--Top Nav Bar-->
    <nav class="topnav">
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Safety System Logo" />
    </nav>

    <!--Header-->
    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>

    <!--Alarm Control Section-->
    <section class="alarm-control">
      <div class="alarm-header">
        <img class="icon" src="/img/alarm_bell.svg" alt="bell icon" />
        <h2>Alarm Control</h2>
      </div>
      <!--Button needed here, for later arming/disarming-->
      <div class="armed-box">
        <p id="armed">ARMED</p>
        <ul>
          <li>Red LED ON</li>
          <li>Motion Sensor ON</li>
          <li>Flame Sensor ON</li>
          <li>Sound Sensor ON</li>
        </ul>
      </div>
      <div class="disarmed-box">
        <p id="disarmed">DISARM</p>
        <ul>
          <li>Green LED ON</li>
          <li>Motion Sensor OFF</li>
          <li>Flame Sensor OFF</li>
          <li>Sound Sensor OFF</li>
        </ul>
      </div>
    </section>

    <!--First row of sensors-->
    <div class="sensors-row">
      <div class="box">
        <div class="box-header">
          <img class="icon" src="/img/motion_detection.svg" />
          <h3>Motion Detection</h3>
        </div>
      </div>

      <div class="box">
        <div class="box-header">
          <img class="icon" src="/img/lock.svg" />
          <h3>Locks</h3>
        </div>
      </div>

      <div class="box">
        <div class="box-header">
          <img class="icon" src="/img/carbon_smoke.svg" />
          <h3>Smoke Detector</h3>
        </div>
      </div>
    </div>

    <!--Second row of sensors-->
    <div class="sensors-row">
      <div class="box-second">
        <div class="box-header">
          <img class="icon" src="/img/temp_icon.svg" />
          <h3>Temperature</h3>
        </div>
      </div>

      <div class="box-second">
        <div class="box-header">
          <img class="icon" src="/img/humidity_icon.svg" />
          <h3>Humidity</h3>
        </div>
      </div>
    </div>

    <section class="activity">
      <h3>Activity</h3>
      <!-- EMPTY container, can add real time values later -->
    </section>
  </main>
</template>
<style>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.home {
  font-family: 'Roboto', sans-serif;
}
</style>
<style scoped>
/*LAYOUT*/

.home {
  color: #484654;
  width: 100%;
  min-height: 100vh;
  background: #ffffff;
  padding-bottom: 40px;
  padding-top: 70px;
  display: flex;
  flex-direction: column;
  align-items: center;
}

.topnav {
  width: 100%;
  background: #054650;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  display: flex;
  justify-content: center;
  align-items: center;
  padding: 8px;
  position: fixed;
  top: 0;
  left: 0;
  height: 40px;
  z-index: 1000;
}

.topnav h1 {
  font-size: 20px;
  font-weight: 500;
}

.logo {
  width: 250px;
  height: auto;
}

.header {
  width: 100%;
  max-width: 900px;
  margin-top: 20px;
}

.myhome-title {
  font-size: 26px;
  color: #333;
}

/*ALARM Section*/

.alarm-control {
  width: 100%;
  max-width: 900px;
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 20px;
  border-radius: 10px;
  margin-top: 15px;
}

.alarm-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

.icon {
  width: 28px;
  height: 28px;
}

.alarm-status {
  margin-top: 15px;
  display: flex;
  justify-content: space-between;
  align-items: flex-start;
}

.armed-box {
  background: #ffb470;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 8px;
  width: 60%;
}

.armed {
  color: #444;
}
/*SENSOR DATA Rows*/

.sensors-row {
  width: 100%;
  max-width: 940px;
  display: flex;
  gap: 20px;
  margin-top: 20px;
}

.box,
.box-second {
  flex: 1;
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 10px;
}

.box-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

/*ACTIVITY Section*/

.activity {
  width: 100%;
  max-width: 900px;
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 20px;
  border-radius: 10px;
  margin-top: 25px;
  min-height: 150px;
}

.activity h3 {
  margin-bottom: 10px;
  color: #333;
}
</style>
