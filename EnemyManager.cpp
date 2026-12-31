#include "include/EnemyManager.h"

EnemyManager::EnemyManager(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight - 200;
}

void EnemyManager::drawBullets(std::vector<Bullet>& enemyBullets) {
				for (Bullet& enemyBullet : enemyBullets) {
					enemyBullet.update();
					enemyBullet.draw();
				}	
    
}
void EnemyManager::update() {
    if (m_spawnTimer <= 0) {
        spawnEnemy();
        m_spawnTimer = m_spawnInterval;
    } else {
        m_spawnTimer--;
    }
    
    for (Enemy& enemy : enemies) {
        enemy.update();
        enemy.draw();
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) {
           return !e.isActive() || e.getPosX() < -64;
        }), enemies.end());

    
}
void EnemyManager::spawnEnemy() {
    int randY = rand() % (m_screenHeight - 64);
    int enemyType = GetRandomValue(1, 3);
    enemies.emplace_back(m_screenWidth, randY, 4, enemyType);
}

int EnemyManager::getKills() {
    return m_kills;
}

void EnemyManager::resetKills() {
    m_kills = 0;
	enemies.clear();
}
void EnemyManager::handleBulletCollisions(std::vector<Bullet>& bullets, Sound& explosion) {
    for (Bullet& bullet : bullets) {
        for (Enemy& enemy : enemies) {
            Texture2D* enemyTexture = enemy.getTexture();
                if (enemy.isActive() && bullet.isActive() &&
                    CheckCollisionRecs(
                        { (float)bullet.getX(), (float)bullet.getY(), (float)Bullet::bulletTexture.width, (float)Bullet::bulletTexture.height },
                        { (float)enemy.getPosX(), (float)enemy.getPosY(), (float)enemyTexture->width, (float)enemyTexture->height }
                ))      {
                            bullet.setActive(false);   
                            enemy.setActive(false); 
                            PlaySound(explosion);
                            m_kills++;
                        }
        }
    }
}

void EnemyManager::handleEnemyShooting(std::vector<Bullet>& enemyBullets,  Player& player) {
    if (m_shootCooldown <= 0) {
        for (Enemy& enemy : enemies) {
            if (std::abs(player.getPosY() - enemy.getPosY()) <=45) {
                enemyBullets.emplace_back(enemy.getPosX(), enemy.getPosY() + 20, -10);
                
            }
        }
        m_shootCooldown = m_shootCooldownInterval; 
    } else {
		m_shootCooldown--;		
	}
						
}	

bool EnemyManager::handlePlayerHit(Player& player, std::vector<Bullet>& enemyBullets, Sound& explosion) {
    for (Bullet& enemyBullet : enemyBullets) {
                        Texture2D* playerTexture = player.getTexture();
                        if (enemyBullet.isActive() &&
                            CheckCollisionRecs(
                                { (float)enemyBullet.getX(), (float)enemyBullet.getY(), (float)Bullet::bulletTexture.width, (float)Bullet::bulletTexture.height },
                                { (float)player.getPosX(), (float)player.getPosY(), (float)playerTexture->width, (float)playerTexture->height }
                            )) 
                        {
           
                                enemyBullet.setActive(false);
                                player.deactivate();
                                PlaySound(explosion);
                                return true;
                                
                        }
                    }
                    return false;
}